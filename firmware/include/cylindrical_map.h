#pragma once

#include <FastLED.h>

class CylindricalMap
{
public:
  CylindricalMap(CRGB *leds, uint8_t columns, uint8_t rows);

  uint16_t index(int16_t column, int16_t row) const;
  CRGB &at(int16_t column, int16_t row);
  const CRGB &at(int16_t column, int16_t row) const;

  int16_t wrapColumn(int16_t column) const;
  uint8_t columns() const;
  uint8_t rows() const;
  uint16_t size() const;
  CRGB *data();

private:
  CRGB *_leds;
  uint8_t _columns;
  uint8_t _rows;
};
