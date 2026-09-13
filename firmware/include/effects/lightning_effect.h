#pragma once

#include "effects/effect.h"
#include "lamp_config.h"

class LightningEffect : public Effect
{
public:
  explicit LightningEffect(CylindricalMap &map);

  void onActivate(uint32_t now) override;
  void render(uint32_t now) override;

private:
  void beginFlashSequence(uint32_t now);

  int8_t _boltColumns[LampConfig::ROWS] = {};
  uint32_t _nextStrikeAt = 0;
  uint32_t _phaseUntil = 0;
  uint8_t _flashesRemaining = 0;
  uint8_t _strikeSize = 1;
  bool _flashVisible = false;
};
