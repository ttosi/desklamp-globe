#include "effects/candy_cane_twinkle_effect.h"
void CandyCaneTwinkleEffect::render(uint32_t now) {
  for (uint8_t x = 0; x < _map.columns(); ++x) for (uint8_t y = 0; y < _map.rows(); ++y) {
    const bool green = ((x + y / 2 + now / 180) % 4) >= 2;
    const uint8_t shimmer = scale8(inoise8(x * 70, y * 70, now / 8), 80);
    _map.at(x, y) = green ? CRGB(0, 55 + shimmer, 12) : CRGB(180 + shimmer / 2, 5, 8);
    if (random8() < 5) _map.at(x, y) += CRGB(80, 55, 12);
  }
}
