#pragma once

#include <Arduino.h>

enum class Scene : uint8_t
{
  SolidRed = 0,
  SolidGreen,
  SolidBlue,
  Lightning,
  Plasma,
  SkyBlue,
  DeepRed,
  SoftOrange,
  PurpleHaze,
  Meteor,
  Helix,
  PulseRings,
  TravelingRing,
  MoonlightDrift,
  DeepOceanGlow,
  HauntedEmbers,
  WitchingHour,
  CandyCaneTwinkle,
  ChristmasGlow,
  Count
};

inline bool isValidScene(uint8_t value)
{
  return value < static_cast<uint8_t>(Scene::Count);
}
