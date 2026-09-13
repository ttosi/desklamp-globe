#include "effects/helix_effect.h"
void HelixEffect::render(uint32_t now) {
  fill_solid(_map.data(), _map.size(), CRGB(1, 1, 3));
  for (uint8_t x = 0; x < _map.columns(); ++x) for (uint8_t y = 0; y < _map.rows(); ++y) {
    const uint8_t wave = sin8(x * (256 / _map.columns()) + y * 22 + now / 10);
    _map.at(x, y) += CHSV(now / 20 + y * 12, 220, qsub8(scale8(wave, wave), 120));
  }
}
