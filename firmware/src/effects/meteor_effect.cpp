#include "effects/meteor_effect.h"

void MeteorEffect::onActivate(uint32_t now) {
  (void)now;
  for (auto &m : _meteors) {
    m.x = random16(_map.columns() * 100) / 100.0f;
    m.y = random16(_map.rows() * 100) / 100.0f;
    m.vx = random16(10, 30) / 100.0f * (random8() & 1 ? 1 : -1);
    m.vy = random16(5, 18) / 100.0f * (random8() & 1 ? 1 : -1);
    m.hue = random8();
  }
}

void MeteorEffect::render(uint32_t now) {
  (void)now;
  fadeToBlackBy(_map.data(), _map.size(), 28);
  for (auto &m : _meteors) {
    m.x += m.vx; m.y += m.vy;
    if (m.x >= _map.columns()) m.x -= _map.columns();
    if (m.x < 0) m.x += _map.columns();
    if (m.y >= _map.rows() - 1) { m.y = _map.rows() - 1; m.vy *= -1; }
    if (m.y <= 0) { m.y = 0; m.vy *= -1; }
    const int x = lroundf(m.x), y = lroundf(m.y);
    _map.at(x, y) += CHSV(m.hue, 110, 255);
    _map.at(x - 1, y) += CHSV(m.hue, 220, 110);
    _map.at(x + 1, y) += CHSV(m.hue, 220, 110);
    if (y > 0) _map.at(x, y - 1) += CHSV(m.hue, 230, 75);
    if (y < _map.rows() - 1) _map.at(x, y + 1) += CHSV(m.hue, 230, 75);
    ++m.hue;
  }
}
