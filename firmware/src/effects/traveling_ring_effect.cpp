#include "effects/traveling_ring_effect.h"
void TravelingRingEffect::render(uint32_t now) {
  fill_solid(_map.data(), _map.size(), CRGB(0, 1, 5));
  const uint8_t ring = beatsin8(4, 0, _map.rows() - 1), hue = now / 25;
  for (uint8_t x = 0; x < _map.columns(); ++x) {
    _map.at(x, ring) += CHSV(hue, 190, 255);
    if (ring > 0) _map.at(x, ring - 1) += CHSV(hue, 220, 90);
    if (ring < _map.rows() - 1) _map.at(x, ring + 1) += CHSV(hue, 220, 90);
    if (ring > 1) _map.at(x, ring - 2) += CHSV(hue, 230, 25);
    if (ring < _map.rows() - 2) _map.at(x, ring + 2) += CHSV(hue, 230, 25);
  }
}
