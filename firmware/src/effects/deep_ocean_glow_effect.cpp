#include "effects/deep_ocean_glow_effect.h"
void DeepOceanGlowEffect::render(uint32_t now) {
  static const CRGBPalette16 palette(CRGB(0,1,5), CRGB(0,3,12), CRGB(0,6,20), CRGB(0,10,30), CRGB(0,18,42), CRGB(0,28,55), CRGB(0,40,65), CRGB(0,55,72), CRGB(0,70,78), CRGB(0,62,75), CRGB(0,48,68), CRGB(0,34,58), CRGB(0,23,46), CRGB(0,14,32), CRGB(0,8,20), CRGB(0,3,10));
  for (uint8_t x = 0; x < _map.columns(); ++x) for (uint8_t y = 0; y < _map.rows(); ++y) {
    const uint8_t n1 = inoise8(x * 44, y * 36, now / 35), wave = sin8(x * 18 + y * 8 + now / 40);
    const uint8_t index = ((uint16_t)n1 + wave) / 2;
    _map.at(x, y) = ColorFromPalette(palette, index, 45 + scale8(index, 100), LINEARBLEND);
  }
}
