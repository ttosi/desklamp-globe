#include "cylindrical_map.h"

CylindricalMap::CylindricalMap(CRGB *leds, uint8_t columns, uint8_t rows)
    : _leds(leds), _columns(columns), _rows(rows)
{
}

uint16_t CylindricalMap::index(int16_t column, int16_t row) const
{
  const uint8_t wrappedColumn = static_cast<uint8_t>(wrapColumn(column));
  const uint8_t clampedRow = static_cast<uint8_t>(constrain(row, 0, _rows - 1));
  const uint8_t physicalRow = (wrappedColumn & 1)
                                  ? (_rows - 1 - clampedRow)
                                  : clampedRow;

  return (wrappedColumn * _rows) + physicalRow;
}

CRGB &CylindricalMap::at(int16_t column, int16_t row)
{
  return _leds[index(column, row)];
}

const CRGB &CylindricalMap::at(int16_t column, int16_t row) const
{
  return _leds[index(column, row)];
}

int16_t CylindricalMap::wrapColumn(int16_t column) const
{
  column %= _columns;
  return column < 0 ? column + _columns : column;
}

uint8_t CylindricalMap::columns() const
{
  return _columns;
}

uint8_t CylindricalMap::rows() const
{
  return _rows;
}

uint16_t CylindricalMap::size() const
{
  return _columns * _rows;
}

CRGB *CylindricalMap::data()
{
  return _leds;
}
