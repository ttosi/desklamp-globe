#pragma once

#include <Preferences.h>

#include "lamp_types.h"

class LampState
{
public:
  void begin();

  bool powerOn() const;
  uint8_t brightness() const;
  Scene scene() const;

  bool setPower(bool powerOn);
  bool setBrightness(uint8_t brightness);
  bool setScene(Scene scene);

private:
  void persist();

  Preferences _preferences;
  bool _powerOn = true;
  uint8_t _brightness = 200;
  Scene _scene = Scene::Plasma;
};
