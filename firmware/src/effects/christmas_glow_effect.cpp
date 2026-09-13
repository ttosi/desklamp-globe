#include "effects/christmas_glow_effect.h"
void ChristmasGlowEffect::render(uint32_t now) {
  for (uint8_t x = 0; x < _map.columns(); ++x) for (uint8_t y = 0; y < _map.rows(); ++y) {
    const uint8_t wave = sin8(x * 19 + y * 13 + now / 24);
    const uint8_t twinkle = inoise8(x * 90 + now / 5, y * 90, now / 11);
    CRGB color = wave < 108 ? CRGB(125, 5, 8) : CRGB(0, 48, 14);
    color.nscale8(100 + scale8(wave, 100));
    if (twinkle > 244) color += CRGB(90, 65, 20);
    _map.at(x, y) = color;
  }
}
