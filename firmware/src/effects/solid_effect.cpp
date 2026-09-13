#include "effects/solid_effect.h"

SolidEffect::SolidEffect(CylindricalMap &map, const CRGB &color)
    : Effect(map), _color(color)
{
}

void SolidEffect::render(uint32_t now)
{
  (void)now;
  fill_solid(&(_map.at(0, 0)), _map.size(), _color);
}
