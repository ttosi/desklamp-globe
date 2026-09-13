#pragma once

#include <Arduino.h>

namespace LampConfig
{
constexpr uint8_t LED_PIN = 4;
constexpr uint8_t COLUMNS = 12;
constexpr uint8_t ROWS = 10;
constexpr uint16_t LED_COUNT = COLUMNS * ROWS;

constexpr uint8_t DEFAULT_BRIGHTNESS = 150;
constexpr uint8_t MAX_BRIGHTNESS = 255;
constexpr uint16_t FRAME_INTERVAL_MS = 20;
constexpr uint16_t POWER_LIMIT_MILLIAMPS = 2200;

constexpr char BLE_DEVICE_NAME[] = "DeskLamp Globe";

// Set to a Scene ID from lamp_types.h (0..11) to force that scene at every
// boot while testing. Leave at -1 to restore the user's persisted scene.
constexpr int8_t STARTUP_SCENE_OVERRIDE = -1;
} // namespace LampConfig
