#include "effects/moonlight_drift_effect.h"
void MoonlightDriftEffect::render(uint32_t now) {
  static const CRGBPalette16 palette(CRGB(0,2,10), CRGB(2,6,20), CRGB(5,12,35), CRGB(10,20,55), CRGB(18,30,80), CRGB(30,40,105), CRGB(45,45,125), CRGB(65,50,140), CRGB(75,55,145), CRGB(60,50,135), CRGB(45,45,120), CRGB(28,38,100), CRGB(15,27,75), CRGB(8,18,50), CRGB(4,10,30), CRGB(1,4,15));
  const uint8_t breathe = beatsin8(3, 90, 170);
  for (uint8_t x = 0; x < _map.columns(); ++x) for (uint8_t y = 0; y < _map.rows(); ++y) {
    const uint8_t n = inoise8(x * 38 + now / 35, y * 38 + now / 55, now / 45);
    _map.at(x, y) = ColorFromPalette(palette, n, scale8(45 + scale8(n, 105), breathe), LINEARBLEND);
  }
}
