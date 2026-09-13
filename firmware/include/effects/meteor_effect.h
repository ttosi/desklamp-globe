#pragma once
#include "effects/effect.h"

class MeteorEffect : public Effect {
public:
  explicit MeteorEffect(CylindricalMap &map) : Effect(map) {}
  void onActivate(uint32_t now) override;
  void render(uint32_t now) override;
private:
  struct Meteor { float x, y, vx, vy; uint8_t hue; };
  static constexpr uint8_t COUNT = 5;
  Meteor _meteors[COUNT]{};
};
