#include "effects/haunted_embers_effect.h"
void HauntedEmbersEffect::render(uint32_t now) {
  for (uint8_t x = 0; x < _map.columns(); ++x) for (uint8_t y = 0; y < _map.rows(); ++y) {
    const uint8_t noise = inoise8(x * 48 + now / 28, y * 42 + now / 19, now / 30);
    const uint8_t flicker = qadd8(scale8(noise, 180), random8(0, 22));
    _map.at(x, y) = noise < 92
        ? CHSV(190 + scale8(noise, 38), 210, scale8(flicker, 75))
        : CHSV(5 + scale8(noise, 22), 245, scale8(flicker, 215));
  }
}
