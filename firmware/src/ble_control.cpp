#include "ble_control.h"

#include <cstring>

#include "lamp_config.h"

namespace
{
constexpr uint8_t PROTOCOL_VERSION = 1;
constexpr char SERVICE_UUID[] = "7e140001-7c60-4d99-8a4f-4e8f4b4f4245";
constexpr char CONTROL_UUID[] = "7e140002-7c60-4d99-8a4f-4e8f4b4f4245";
constexpr char STATE_UUID[] = "7e140003-7c60-4d99-8a4f-4e8f4b4f4245";

enum MessageType : uint8_t
{
  GetState = 0x01,
  SetPower = 0x02,
  SetBrightness = 0x03,
  SetScene = 0x04,
  State = 0x80,
  Ack = 0x81
};

enum Status : uint8_t
{
  Ok = 0x00,
  BadVersion = 0x01,
  BadLength = 0x02,
  UnknownMessage = 0x03,
  InvalidValue = 0x04
};

class ControlCallbacks : public NimBLECharacteristicCallbacks
{
public:
  explicit ControlCallbacks(BleControl &control) : _control(control) {}

  void onWrite(NimBLECharacteristic *characteristic,
               NimBLEConnInfo &connectionInfo) override
  {
    (void)connectionInfo;
    _control.handleWrite(characteristic->getValue());
  }

private:
  BleControl &_control;
};

class ServerCallbacks : public NimBLEServerCallbacks
{
public:
  explicit ServerCallbacks(BleControl &control) : _control(control) {}

  void onConnect(NimBLEServer *server, NimBLEConnInfo &connectionInfo) override
  {
    (void)server;
    (void)connectionInfo;
    _control.setConnected(true);
  }

  void onDisconnect(NimBLEServer *server, NimBLEConnInfo &connectionInfo,
                    int reason) override
  {
    (void)server;
    (void)connectionInfo;
    (void)reason;
    _control.setConnected(false);
    NimBLEDevice::startAdvertising();
  }

private:
  BleControl &_control;
};
} // namespace

void BleControl::begin(const LampState &state)
{
  _commandQueue = xQueueCreate(8, sizeof(Command));

  NimBLEDevice::init(LampConfig::BLE_DEVICE_NAME);
  NimBLEDevice::setPower(3);

  NimBLEServer *server = NimBLEDevice::createServer();
  server->setCallbacks(new ServerCallbacks(*this));

  NimBLEService *service = server->createService(SERVICE_UUID);
  NimBLECharacteristic *controlCharacteristic = service->createCharacteristic(
      CONTROL_UUID, NIMBLE_PROPERTY::WRITE | NIMBLE_PROPERTY::WRITE_NR);
  controlCharacteristic->setCallbacks(new ControlCallbacks(*this));

  _stateCharacteristic = service->createCharacteristic(
      STATE_UUID, NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::NOTIFY);

  publishState(state);

  NimBLEAdvertising *advertising = NimBLEDevice::getAdvertising();
  advertising->addServiceUUID(SERVICE_UUID);
  advertising->setName(LampConfig::BLE_DEVICE_NAME);
  advertising->enableScanResponse(true);
  NimBLEDevice::startAdvertising();
}

bool BleControl::process(LampState &state)
{
  if (_commandQueue == nullptr)
  {
    return false;
  }

  bool stateChanged = false;
  Command command{};
  while (xQueueReceive(_commandQueue, &command, 0) == pdTRUE)
  {
    uint8_t status = command.parseStatus;

    if (status == Ok)
    {
      switch (command.type)
      {
      case GetState:
        status = command.payloadLength == 0 ? Ok : BadLength;
        break;
      case SetPower:
        if (command.payloadLength != 1)
        {
          status = BadLength;
        }
        else if (command.payload[0] > 1)
        {
          status = InvalidValue;
        }
        else
        {
          stateChanged |= state.setPower(command.payload[0] == 1);
        }
        break;
      case SetBrightness:
        if (command.payloadLength != 1)
        {
          status = BadLength;
        }
        else
        {
          stateChanged |= state.setBrightness(command.payload[0]);
        }
        break;
      case SetScene:
        if (command.payloadLength != 1)
        {
          status = BadLength;
        }
        else if (!isValidScene(command.payload[0]))
        {
          status = InvalidValue;
        }
        else
        {
          stateChanged |= state.setScene(
              static_cast<Scene>(command.payload[0]));
        }
        break;
      default:
        status = UnknownMessage;
        break;
      }
    }

    sendAck(command.sequence, command.type, status);
    publishState(state, command.sequence);
  }

  return stateChanged;
}

void BleControl::handleWrite(const std::string &value)
{
  Command command{};
  command.parseStatus = Ok;

  if (value.size() < 4)
  {
    command.parseStatus = BadLength;
  }
  else
  {
    command.type = static_cast<uint8_t>(value[1]);
    command.sequence = static_cast<uint8_t>(value[2]);
    command.payloadLength = static_cast<uint8_t>(value[3]);

    if (static_cast<uint8_t>(value[0]) != PROTOCOL_VERSION)
    {
      command.parseStatus = BadVersion;
    }
    else if (command.payloadLength > sizeof(command.payload) ||
             value.size() != static_cast<size_t>(4 + command.payloadLength))
    {
      command.parseStatus = BadLength;
    }
    else if (command.payloadLength > 0)
    {
      memcpy(command.payload, value.data() + 4, command.payloadLength);
    }
  }

  if (_commandQueue != nullptr)
  {
    xQueueSend(_commandQueue, &command, 0);
  }
}

void BleControl::setConnected(bool connected)
{
  _connected = connected;
}

void BleControl::sendAck(uint8_t sequence, uint8_t requestType, uint8_t status)
{
  const uint8_t payload[] = {requestType, status};
  sendFrame(Ack, sequence, payload, sizeof(payload));
}

void BleControl::publishState(const LampState &state, uint8_t sequence)
{
  const uint8_t payload[] = {
      state.powerOn() ? uint8_t{1} : uint8_t{0}, state.brightness(),
      static_cast<uint8_t>(state.scene())};
  sendFrame(State, sequence, payload, sizeof(payload));
}

void BleControl::sendFrame(uint8_t type, uint8_t sequence,
                           const uint8_t *payload, uint8_t payloadLength)
{
  if (_stateCharacteristic == nullptr)
  {
    return;
  }

  uint8_t frame[12] = {PROTOCOL_VERSION, type, sequence, payloadLength};
  if (payloadLength > 0)
  {
    memcpy(frame + 4, payload, payloadLength);
  }
  _stateCharacteristic->setValue(frame, 4 + payloadLength);
  if (_connected)
  {
    _stateCharacteristic->notify();
  }
}
