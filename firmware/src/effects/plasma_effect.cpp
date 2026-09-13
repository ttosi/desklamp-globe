#include "effects/plasma_effect.h"

PlasmaEffect::PlasmaEffect(CylindricalMap &map) : Effect(map)
{
}

void PlasmaEffect::render(uint32_t now)
{
  const uint8_t timeA = now / 7;
  const uint8_t timeB = now / 11;

  for (uint8_t column = 0; column < _map.columns(); ++column)
  {
    const uint8_t around = (static_cast<uint16_t>(column) * 256) /
                           _map.columns();

    for (uint8_t row = 0; row < _map.rows(); ++row)
    {
      const uint8_t vertical = (static_cast<uint16_t>(row) * 255) /
                               (_map.rows() - 1);
      const uint8_t waveA = sin8(around + timeA);
      const uint8_t waveB = sin8(around + timeB);
      const uint8_t waveC = sin8(vertical + (now / 9));
      const uint8_t waveD = sin8(vertical - (now / 14));
      const uint8_t waveE = sin8(around * 19 / 22 + vertical * 23 / 28 + now / 12);
      const uint8_t waveF = sin8(around * 31 / 22 - vertical * 17 / 28 - now / 17);
      const uint8_t value = (static_cast<uint16_t>(waveA) + waveB + waveC +
                             waveD + waveE + waveF) / 6;

      _map.at(column, row) = CHSV(value + (now / 24), 235,
                                  qadd8(110, scale8(value, 145)));
    }
  }
}
