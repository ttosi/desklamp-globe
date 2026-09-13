#include "effects/lightning_effect.h"

namespace
{
bool timeReached(uint32_t now, uint32_t target)
{
  return static_cast<int32_t>(now - target) >= 0;
}
} // namespace

LightningEffect::LightningEffect(CylindricalMap &map) : Effect(map)
{
}

void LightningEffect::onActivate(uint32_t now)
{
  _flashesRemaining = 0;
  _strikeSize = 1;
  _flashVisible = false;
  _nextStrikeAt = now + random16(250, 1600);
  _phaseUntil = now;
}

void LightningEffect::beginFlashSequence(uint32_t now)
{
  int16_t column = random8(_map.columns());
  for (int16_t row = _map.rows() - 1; row >= 0; --row)
  {
    if (row != _map.rows() - 1 && random8() < 90)
    {
      column += random8(2) ? 1 : -1;
    }
    _boltColumns[row] = _map.wrapColumn(column);
  }

  const uint8_t roll = random8();
  _strikeSize = roll < 175 ? 1 : (roll < 235 ? 2 : 3);
  _flashesRemaining = _strikeSize == 1 ? random8(1, 3) :
                      (_strikeSize == 2 ? random8(2, 4) : random8(3, 5));
  _flashVisible = true;
  _phaseUntil = now + random16(30, 75);
}

void LightningEffect::render(uint32_t now)
{
  for (uint8_t column = 0; column < _map.columns(); ++column)
  {
    const uint8_t angle = (static_cast<uint16_t>(column) * 256) /
                          _map.columns();
    const uint16_t noiseX = 500 + (cos8(angle) * 3);
    const uint16_t noiseY = 500 + (sin8(angle) * 3);

    for (uint8_t row = 0; row < _map.rows(); ++row)
    {
      const uint8_t cloud = inoise8(noiseX + (now / 35),
                                    noiseY + (row * 38), now / 24);
      const uint8_t level = scale8(cloud, 42) + 3;
      _map.at(column, row) = CRGB(level / 5, level / 3, level);
    }
  }

  if (_flashesRemaining == 0 && timeReached(now, _nextStrikeAt))
  {
    beginFlashSequence(now);
  }
  else if (_flashesRemaining > 0 && timeReached(now, _phaseUntil))
  {
    if (_flashVisible)
    {
      _flashVisible = false;
      --_flashesRemaining;
      if (_flashesRemaining == 0)
      {
        _nextStrikeAt = now + random16(1400, 4800);
      }
      else
      {
        _phaseUntil = now + random16(45, 140);
      }
    }
    else
    {
      _flashVisible = true;
      _phaseUntil = now + random16(25, 65);
    }
  }

  if (!_flashVisible)
  {
    return;
  }

  if (_strikeSize == 3)
  {
    for (uint8_t column = 0; column < _map.columns(); ++column)
    {
      for (uint8_t row = 0; row < _map.rows(); ++row)
      {
        const uint8_t wash = random8(35, 105);
        _map.at(column, row) += CRGB(wash, wash, qadd8(wash, 75));
      }
    }
  }

  for (uint8_t row = 0; row < _map.rows(); ++row)
  {
    const int16_t column = _boltColumns[row];
    _map.at(column, row) = CRGB(225, 240, 255);
    _map.at(column - 1, row) += CRGB(35, 45, 90);
    _map.at(column + 1, row) += CRGB(35, 45, 90);
  }
}
