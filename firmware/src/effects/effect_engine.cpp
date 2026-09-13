#include "effects/effect_engine.h"

EffectEngine::EffectEngine(CylindricalMap &map)
    : _solidRed(map, CRGB::Red), _solidGreen(map, CRGB::Green),
      _solidBlue(map, CRGB::Blue), _skyBlue(map, CRGB(70, 170, 255)),
      _deepRed(map, CRGB(150, 5, 8)), _softOrange(map, CRGB(255, 95, 28)),
      _purpleHaze(map, CRGB(125, 45, 180)), _lightning(map), _plasma(map),
      _meteor(map), _helix(map), _pulseRings(map), _travelingRing(map),
      _moonlightDrift(map), _deepOceanGlow(map), _hauntedEmbers(map),
      _witchingHour(map), _candyCaneTwinkle(map), _christmasGlow(map),
      _effects{&_solidRed, &_solidGreen, &_solidBlue, &_lightning, &_plasma,
               &_skyBlue, &_deepRed, &_softOrange, &_purpleHaze, &_meteor,
               &_helix, &_pulseRings, &_travelingRing, &_moonlightDrift,
               &_deepOceanGlow, &_hauntedEmbers, &_witchingHour,
               &_candyCaneTwinkle, &_christmasGlow}
{
}

void EffectEngine::begin()
{
  for (Effect *effect : _effects)
  {
    effect->begin();
  }
}

void EffectEngine::render(Scene scene, uint32_t now)
{
  uint8_t sceneIndex = static_cast<uint8_t>(scene);
  if (!isValidScene(sceneIndex))
  {
    scene = Scene::SolidRed;
    sceneIndex = static_cast<uint8_t>(scene);
  }

  Effect *effect = _effects[sceneIndex];
  if (scene != _activeScene)
  {
    FastLED.clear();
    effect->onActivate(now);
    _activeScene = scene;
  }

  effect->render(now);
}
