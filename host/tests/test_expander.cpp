#include <array>
#include <cassert>
#include <cstdio>
#include "driver/i2c_master.h"
#include "freertos/task.h"

// A firmware-based slave can ACK before its application handles the command.
// A second request before it handles the first replaces its pending command.
// Reading a writable register is deliberately unsafe, as observed on this unit.
namespace {
unsigned now_ms, ready_at, lost_commands, unsafe_reads;
bool pending, fail_next;
std::uint8_t pending_reg, pending_value, last_value;
std::array<std::uint8_t, 7> registers{};
void service() {
    if (pending && now_ms >= ready_at) {
        registers[pending_reg] = pending_value;
        pending = false;
    }
}
std::uint8_t pins() {
    return (registers[3] & registers[2]) | static_cast<std::uint8_t>(~registers[2]);
}
}
void vTaskDelay(TickType_t ticks) { now_ms += ticks; service(); }
esp_err_t i2c_master_bus_add_device(i2c_master_bus_handle_t bus,
    const i2c_device_config_t* cfg, i2c_master_dev_handle_t* dev) {
    assert(bus && cfg->device_address == 0x24 && !cfg->flags.disable_ack_check);
    *dev = bus;
    return ESP_OK;
}
esp_err_t i2c_master_transmit(i2c_master_dev_handle_t dev, const void* data, std::size_t n, int timeout) {
    assert(dev && n == 2 && timeout > 0);
    if (fail_next) { fail_next = false; return ESP_ERR_TIMEOUT; }
    service();
    if (pending) ++lost_commands;
    const auto* p = static_cast<const std::uint8_t*>(data);
    assert(p[0] == 2 || p[0] == 3 || p[0] == 5);
    pending_reg = p[0]; pending_value = last_value = p[1];
    pending = true; ready_at = now_ms + 4;
    return ESP_OK;
}
esp_err_t i2c_master_transmit_receive(i2c_master_dev_handle_t dev, const void* data,
    std::size_t tx_size, void* result, std::size_t rx_size, int timeout) {
    assert(dev && tx_size == 1 && rx_size == 1 && timeout > 0);
    service();
    const auto reg = *static_cast<const std::uint8_t*>(data);
    if (reg != 4) { ++unsafe_reads; registers.at(reg) = last_value; }
    *static_cast<std::uint8_t*>(result) = reg == 4 ? pins() : registers.at(reg);
    return ESP_OK;
}

// Compile the actual C driver against the narrow transport double above.
#include "../../components/board_waveshare_7b/board_7b_expander.c"

int main() {
    int bus;
    assert(board_7b_expander_init(&bus) == ESP_OK);
    assert(registers[2] == 0xff && registers[3] == 0xff);
    for (int cycle = 0; cycle < 4; ++cycle) {
        assert(board_7b_expander_set_brightness(0) == ESP_OK);
        assert(board_7b_expander_output(BOARD_7B_EXIO_BACKLIGHT_ENABLE, false) == ESP_OK);
        board_7b_expander_log_enable();
        assert(registers[5] == 255 && !(pins() & 4));
        assert((pins() & 0x4a) == 0x4a); // touch reset, LCD reset and bias stay on
        assert(board_7b_expander_set_brightness(100) == ESP_OK);
        assert(board_7b_expander_output(BOARD_7B_EXIO_BACKLIGHT_ENABLE, true) == ESP_OK);
        assert(board_7b_expander_set_brightness(82) == ESP_OK);
        board_7b_expander_log_enable();
        assert((pins() & 4) && registers[5] == 45);
    }
    // A failed transfer must not poison the output shadow used by the next one.
    fail_next = true;
    assert(board_7b_expander_output(BOARD_7B_EXIO_TOUCH_RESET, false) == ESP_ERR_TIMEOUT);
    assert(board_7b_expander_output(BOARD_7B_EXIO_BACKLIGHT_ENABLE, false) == ESP_OK);
    assert((pins() & 2) && !(pins() & 4));
    assert(lost_commands == 0 && unsafe_reads == 0);
    std::puts("Expander command pacing, safe readback and repeated power cycles passed");
}
