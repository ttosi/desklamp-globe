#pragma once

#include <NimBLEDevice.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

#include "lamp_state.h"

class BleControl
{
public:
  void begin(const LampState &state);
  bool process(LampState &state);

  void handleWrite(const std::string &value);
  void setConnected(bool connected);

private:
  struct Command
  {
    uint8_t type;
    uint8_t sequence;
    uint8_t payloadLength;
    uint8_t payload[8];
    uint8_t parseStatus;
  };

  void sendAck(uint8_t sequence, uint8_t requestType, uint8_t status);
  void publishState(const LampState &state, uint8_t sequence = 0);
  void sendFrame(uint8_t type, uint8_t sequence, const uint8_t *payload,
                 uint8_t payloadLength);

  QueueHandle_t _commandQueue = nullptr;
  NimBLECharacteristic *_stateCharacteristic = nullptr;
  bool _connected = false;
};
