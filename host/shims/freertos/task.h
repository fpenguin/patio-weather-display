#pragma once
using TickType_t = unsigned;
#define pdMS_TO_TICKS(ms) (static_cast<TickType_t>(ms))
void vTaskDelay(TickType_t ticks);
