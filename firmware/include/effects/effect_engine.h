#pragma once

#include "effects/lightning_effect.h"
#include "effects/plasma_effect.h"
#include "effects/solid_effect.h"
#include "effects/deep_ocean_glow_effect.h"
#include "effects/candy_cane_twinkle_effect.h"
#include "effects/christmas_glow_effect.h"
#include "effects/haunted_embers_effect.h"
#include "effects/helix_effect.h"
#include "effects/meteor_effect.h"
#include "effects/moonlight_drift_effect.h"
#include "effects/pulse_rings_effect.h"
#include "effects/traveling_ring_effect.h"
#include "effects/witching_hour_effect.h"
#include "lamp_types.h"

class EffectEngine
{
public:
  explicit EffectEngine(CylindricalMap &map);

  void begin();
  void render(Scene scene, uint32_t now);

private:
  static constexpr uint8_t EFFECT_COUNT = static_cast<uint8_t>(Scene::Count);

  SolidEffect _solidRed;
  SolidEffect _solidGreen;
  SolidEffect _solidBlue;
  SolidEffect _skyBlue;
  SolidEffect _deepRed;
  SolidEffect _softOrange;
  SolidEffect _purpleHaze;
  LightningEffect _lightning;
  PlasmaEffect _plasma;
  MeteorEffect _meteor;
  HelixEffect _helix;
  PulseRingsEffect _pulseRings;
  TravelingRingEffect _travelingRing;
  MoonlightDriftEffect _moonlightDrift;
  DeepOceanGlowEffect _deepOceanGlow;
  HauntedEmbersEffect _hauntedEmbers;
  WitchingHourEffect _witchingHour;
  CandyCaneTwinkleEffect _candyCaneTwinkle;
  ChristmasGlowEffect _christmasGlow;
  Effect *_effects[EFFECT_COUNT];
  Scene _activeScene = Scene::Count;
};
