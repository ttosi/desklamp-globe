#include <Arduino.h>
#include <FastLED.h>

// ============================================================
// HARDWARE
// ============================================================

constexpr uint8_t LED_PIN = 4;

constexpr uint8_t WIDTH = 10;
constexpr uint8_t HEIGHT = 13;

constexpr uint16_t NUM_LEDS = WIDTH * HEIGHT;

constexpr uint8_t BRIGHTNESS = 100;

CRGB leds[NUM_LEDS];

// ============================================================
// CYLINDRICAL MAPPING
// ============================================================
//
// Logical coordinates:
//
// x = column around the globe
//     0..9
//
// y = vertical position
//     0 = bottom
//     12 = top
//
// Physical strip wiring:
//
// Column 0: bottom -> top
// Column 1: top    -> bottom
// Column 2: bottom -> top
// Column 3: top    -> bottom
// etc.
//
// ============================================================

uint16_t XY(uint8_t x, uint8_t y)
{
  x %= WIDTH;

  if (y >= HEIGHT)
  {
    y = HEIGHT - 1;
  }

  // Odd numbered columns run physically backwards.
  if (x & 1)
  {
    return x * HEIGHT + (HEIGHT - 1 - y);
  }

  return x * HEIGHT + y;
}

// Convenient logical pixel accessor.

CRGB &pixel(uint8_t x, uint8_t y)
{
  return leds[XY(x, y)];
}

// ============================================================
// TEST SETTINGS
// ============================================================

constexpr uint16_t COLUMN_DISPLAY_MS = 1500;
constexpr uint16_t ROW_DISPLAY_MS = 750;
constexpr uint16_t PIXEL_DISPLAY_MS = 100;

// ============================================================
// TEST FUNCTIONS
// ============================================================

void testColumns();
void testRows();
void testPhysicalOrder();
void testLogicalSnake();

// ============================================================
// SETUP
// ============================================================

void setup()
{
  FastLED.addLeds<WS2812B, LED_PIN, GRB>(
      leds,
      NUM_LEDS);

  FastLED.setBrightness(BRIGHTNESS);

  FastLED.clear(true);

  delay(1000);
}

// ============================================================
// MAIN LOOP
// ============================================================

void loop()
{

  // ----------------------------------------------------------
  // TEST 1:
  // One logical column at a time.
  //
  // You should see a full vertical strip light up,
  // then the next strip around the holder.
  // ----------------------------------------------------------

  testColumns();

  delay(1000);

  // ----------------------------------------------------------
  // TEST 2:
  // One horizontal logical row at a time.
  //
  // You should see a horizontal "ring" move from
  // bottom to top.
  // ----------------------------------------------------------

  testRows();

  delay(1000);

  // ----------------------------------------------------------
  // TEST 3:
  // Raw physical LED order.
  //
  // A single white LED walks from LED 0 through LED 129.
  //
  // This lets you visually confirm the actual wiring path.
  // ----------------------------------------------------------

  testPhysicalOrder();

  delay(1000);

  // ----------------------------------------------------------
  // TEST 4:
  // Logical coordinate test.
  //
  // A pixel walks bottom->top in every logical column,
  // regardless of the physical serpentine direction.
  // ----------------------------------------------------------

  testLogicalSnake();

  delay(2000);
}

// ============================================================
// TEST 1: COLUMNS
// ============================================================

void testColumns()
{

  for (uint8_t x = 0; x < WIDTH; x++)
  {

    FastLED.clear();

    for (uint8_t y = 0; y < HEIGHT; y++)
    {
      pixel(x, y) = CRGB::Red;
    }

    FastLED.show();

    delay(COLUMN_DISPLAY_MS);
  }

  FastLED.clear(true);
}

// ============================================================
// TEST 2: ROWS
// ============================================================

void testRows()
{

  for (uint8_t y = 0; y < HEIGHT; y++)
  {

    FastLED.clear();

    for (uint8_t x = 0; x < WIDTH; x++)
    {
      pixel(x, y) = CRGB::Blue;
    }

    FastLED.show();

    delay(ROW_DISPLAY_MS);
  }

  FastLED.clear(true);
}

// ============================================================
// TEST 3: RAW PHYSICAL STRIP ORDER
// ============================================================

void testPhysicalOrder()
{

  for (uint16_t i = 0; i < NUM_LEDS; i++)
  {

    FastLED.clear();

    leds[i] = CRGB::White;

    FastLED.show();

    delay(PIXEL_DISPLAY_MS);
  }

  FastLED.clear(true);
}

// ============================================================
// TEST 4: LOGICAL BOTTOM -> TOP
// ============================================================

void testLogicalSnake()
{

  for (uint8_t x = 0; x < WIDTH; x++)
  {

    for (uint8_t y = 0; y < HEIGHT; y++)
    {

      FastLED.clear();

      pixel(x, y) = CRGB::Green;

      FastLED.show();

      delay(100);
    }
  }

  FastLED.clear(true);
}