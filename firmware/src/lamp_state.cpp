#include "lamp_state.h"

#include "lamp_config.h"

namespace
{
constexpr char PREFERENCES_NAMESPACE[] = "lamp";
constexpr char POWER_KEY[] = "power";
constexpr char BRIGHTNESS_KEY[] = "bright";
constexpr char SCENE_KEY[] = "scene";
} // namespace

void LampState::begin()
{
  _preferences.begin(PREFERENCES_NAMESPACE, false);
  _powerOn = _preferences.getBool(POWER_KEY, true);
  _brightness = min(_preferences.getUChar(BRIGHTNESS_KEY,
                                          LampConfig::DEFAULT_BRIGHTNESS),
                    LampConfig::MAX_BRIGHTNESS);

  const uint8_t storedScene = _preferences.getUChar(
      SCENE_KEY, static_cast<uint8_t>(Scene::Plasma));
  _scene = isValidScene(storedScene) ? static_cast<Scene>(storedScene)
                                     : Scene::Plasma;

  if (LampConfig::STARTUP_SCENE_OVERRIDE >= 0 &&
      isValidScene(LampConfig::STARTUP_SCENE_OVERRIDE))
  {
    _scene = static_cast<Scene>(LampConfig::STARTUP_SCENE_OVERRIDE);
  }
}

bool LampState::powerOn() const
{
  return _powerOn;
}

uint8_t LampState::brightness() const
{
  return _brightness;
}

Scene LampState::scene() const
{
  return _scene;
}

bool LampState::setPower(bool powerOn)
{
  if (_powerOn == powerOn)
  {
    return false;
  }
  _powerOn = powerOn;
  persist();
  return true;
}

bool LampState::setBrightness(uint8_t brightness)
{
  brightness = min(brightness, LampConfig::MAX_BRIGHTNESS);
  if (_brightness == brightness)
  {
    return false;
  }
  _brightness = brightness;
  persist();
  return true;
}

bool LampState::setScene(Scene scene)
{
  if (_scene == scene)
  {
    return false;
  }
  _scene = scene;
  persist();
  return true;
}

void LampState::persist()
{
  _preferences.putBool(POWER_KEY, _powerOn);
  _preferences.putUChar(BRIGHTNESS_KEY, _brightness);
  _preferences.putUChar(SCENE_KEY, static_cast<uint8_t>(_scene));
}
