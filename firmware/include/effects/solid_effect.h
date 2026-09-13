#pragma once

#include "effects/effect.h"

class SolidEffect : public Effect
{
public:
  SolidEffect(CylindricalMap &map, const CRGB &color);
  void render(uint32_t now) override;

private:
  CRGB _color;
};
