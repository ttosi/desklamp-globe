#pragma once

#include "cylindrical_map.h"

class Effect
{
public:
  explicit Effect(CylindricalMap &map) : _map(map) {}
  virtual ~Effect() = default;

  virtual void begin() {}
  virtual void onActivate(uint32_t now) { (void)now; }
  virtual void render(uint32_t now) = 0;

protected:
  CylindricalMap &_map;
};
