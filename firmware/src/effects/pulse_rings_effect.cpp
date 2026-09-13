#include "effects/pulse_rings_effect.h"
void PulseRingsEffect::render(uint32_t now) {
  fill_solid(_map.data(), _map.size(), CRGB(2, 2, 5));
  const uint8_t center = beatsin8(5, 2, _map.rows() - 3);
  for (uint8_t x = 0; x < _map.columns(); ++x) for (uint8_t y = 0; y < _map.rows(); ++y) {
    const uint8_t distance = abs((int)y - (int)center);
    const uint8_t wave = sin8(distance * 48 - now / 8);
    _map.at(x, y) += CHSV(now / 18 + x * 12, 230, qsub8(scale8(wave, wave), 100));
  }
}
