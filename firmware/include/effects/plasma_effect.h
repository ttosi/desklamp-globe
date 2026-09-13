#pragma once

#include "effects/effect.h"

class PlasmaEffect : public Effect
{
public:
  explicit PlasmaEffect(CylindricalMap &map);
  void render(uint32_t now) override;
};
