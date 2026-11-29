#pragma once
#include <cstddef>
#include <cstdint>
#include "esp_err.h"
using i2c_master_bus_handle_t = void*;
using i2c_master_dev_handle_t = void*;
constexpr unsigned I2C_ADDR_BIT_LEN_7 = 7;
struct i2c_device_config_t {
    unsigned dev_addr_length, device_address, scl_speed_hz, scl_wait_us;
    struct { unsigned disable_ack_check; } flags;
};
esp_err_t i2c_master_bus_add_device(i2c_master_bus_handle_t, const i2c_device_config_t*, i2c_master_dev_handle_t*);
esp_err_t i2c_master_transmit(i2c_master_dev_handle_t, const void*, std::size_t, int);
esp_err_t i2c_master_transmit_receive(i2c_master_dev_handle_t, const void*, std::size_t, void*, std::size_t, int);
