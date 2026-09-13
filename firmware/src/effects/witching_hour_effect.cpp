#include "effects/witching_hour_effect.h"
void WitchingHourEffect::render(uint32_t now) {
  for (uint8_t x = 0; x < _map.columns(); ++x) for (uint8_t y = 0; y < _map.rows(); ++y) {
    const uint8_t wave = sin8(x * 23 + y * 17 + now / 18);
    const uint8_t mist = inoise8(x * 35 + now / 45, y * 35 - now / 31, now / 50);
    const uint8_t value = qadd8(scale8(wave, 130), scale8(mist, 100));
    _map.at(x, y) = CHSV(92 + scale8(wave, 70), 210, scale8(value, 180));
  }
}
