#include <Arduino.h>
#include <FastLED.h>

// ============================================================
// HARDWARE
// ============================================================

constexpr uint8_t LED_PIN = 4;

constexpr uint8_t WIDTH = 10;  // columns around circumference
constexpr uint8_t HEIGHT = 13; // LEDs vertically
constexpr uint16_t NUM_LEDS = WIDTH * HEIGHT;

constexpr uint8_t BRIGHTNESS = 200;

constexpr uint16_t FRAME_TIME_MS = 20; // ~50 FPS
constexpr uint32_t EFFECT_TIME_MS = 15000;

CRGB leds[NUM_LEDS];

// ============================================================
// CYLINDRICAL MAPPING
// ============================================================
//
// Physical strip:
//
// column 0: bottom -> top
// column 1: top    -> bottom
// column 2: bottom -> top
// column 3: top    -> bottom
// ...
//
// Logical coordinates:
//
// row 0          = bottom
// row HEIGHT - 1 = top
//
// Columns wrap:
// column 9 is beside column 0.
//
// ============================================================

uint16_t XY(uint8_t column, uint8_t row)
{
  column %= WIDTH;

  if (row >= HEIGHT)
  {
    row = HEIGHT - 1;
  }

  if (column & 1)
  {
    // Odd columns physically run top -> bottom.
    return column * HEIGHT + (HEIGHT - 1 - row);
  }

  // Even columns physically run bottom -> top.
  return column * HEIGHT + row;
}

// Safe pixel accessor

CRGB &pixel(uint8_t column, uint8_t row)
{
  return leds[XY(column, row)];
}

// Wrap column coordinates around cylinder.

int wrapColumn(int column)
{
  while (column < 0)
  {
    column += WIDTH;
  }

  while (column >= WIDTH)
  {
    column -= WIDTH;
  }

  return column;
}

// ============================================================
// EFFECT SELECTION
// ============================================================

enum Effect : uint8_t
{
  AURORA,
  RAIN,
  LIGHTNING,
  FIRE,
  PLASMA,
  COMETS,
  EFFECT_COUNT
};

Effect currentEffect = AURORA;

uint32_t effectStarted = 0;

// ============================================================
// GLOBAL STATE
// ============================================================

// ------------------------------------------------------------
// Rain
// ------------------------------------------------------------

struct RainDrop
{
  int8_t column;
  int8_t row;
  uint8_t speed;
};

constexpr uint8_t RAIN_COUNT = 14;

RainDrop rainDrops[RAIN_COUNT];

// ------------------------------------------------------------
// Comets
// ------------------------------------------------------------

struct Comet
{
  float column;
  float row;

  float columnSpeed;
  float rowSpeed;

  uint8_t hue;
};

constexpr uint8_t COMET_COUNT = 4;

Comet comets[COMET_COUNT];

// ------------------------------------------------------------
// Lightning
// ------------------------------------------------------------

uint32_t nextLightning = 0;

uint8_t lightningColumn = 0;
uint8_t lightningFlashCount = 0;

uint32_t lightningFlashUntil = 0;

// ============================================================
// EFFECT DECLARATIONS
// ============================================================

void effectAurora();
void effectRain();
void effectLightning();
void effectFire();
void effectPlasma();
void effectComets();

void initializeRain();
void initializeComets();

// ============================================================
// SETUP
// ============================================================

void setup()
{

  FastLED.addLeds<WS2812B, LED_PIN, GRB>(
             leds,
             NUM_LEDS)
      .setCorrection(TypicalLEDStrip);

  FastLED.setBrightness(BRIGHTNESS);

  // Appropriate for your ~3A USB supply.
  FastLED.setMaxPowerInVoltsAndMilliamps(
      5,
      2500);

  FastLED.clear(true);

  random16_set_seed(
      analogRead(A0) ^ micros());

  initializeRain();
  initializeComets();

  effectStarted = millis();
}

// ============================================================
// MAIN LOOP
// ============================================================

void loop()
{

  switch (currentEffect)
  {

  case AURORA:
    effectAurora();
    break;

  case RAIN:
    effectRain();
    break;

  case LIGHTNING:
    effectLightning();
    break;

  case FIRE:
    effectFire();
    break;

  case PLASMA:
    effectPlasma();
    break;

  case COMETS:
    effectComets();
    break;

  default:
    currentEffect = AURORA;
    break;
  }

  FastLED.show();

  FastLED.delay(FRAME_TIME_MS);

  // ----------------------------------------------------------
  // Automatically cycle effects
  // ----------------------------------------------------------

  if (
      millis() - effectStarted >= EFFECT_TIME_MS)
  {

    currentEffect = static_cast<Effect>(
        (currentEffect + 1) % EFFECT_COUNT);

    effectStarted = millis();

    FastLED.clear();

    // Reset stateful effects.

    if (currentEffect == RAIN)
    {
      initializeRain();
    }

    if (currentEffect == COMETS)
    {
      initializeComets();
    }
  }
}

// ============================================================
// 1. ROTATING AURORA
// ============================================================
//
// Flowing vertical curtains.
//
// Noise creates the organic shape.
// Horizontal phase movement makes the entire aurora rotate
// around the cylinder.
//
// ============================================================

void effectAurora()
{

  uint32_t now = millis();

  uint16_t rotation =
      now / 12;

  uint16_t verticalMovement =
      now / 35;

  for (
      uint8_t x = 0;
      x < WIDTH;
      x++)
  {

    for (
        uint8_t y = 0;
        y < HEIGHT;
        y++)
    {

      // ------------------------------------------------------
      // Organic flowing noise
      // ------------------------------------------------------

      uint8_t noise = inoise8(
          x * 55 + rotation,
          y * 34 + verticalMovement,
          now / 10);

      // ------------------------------------------------------
      // Create brighter vertical curtains
      // ------------------------------------------------------

      uint8_t wave =
          sin8(
              x * 32 +
              y * 10 +
              now / 18);

      uint8_t brightness =
          scale8(
              noise,
              wave);

      brightness =
          qsub8(
              brightness,
              45);

      // ------------------------------------------------------
      // Aurora palette:
      //
      // green -> aqua -> blue -> purple
      // ------------------------------------------------------

      uint8_t hue =
          85 +
          scale8(
              noise,
              75);

      pixel(x, y) =
          CHSV(
              hue,
              220,
              brightness);
    }
  }
}

// ============================================================
// 2. RAIN
// ============================================================
//
// Actual vertical falling drops.
//
// Multiple columns operate independently.
//
// ============================================================

void initializeRain()
{

  for (
      uint8_t i = 0;
      i < RAIN_COUNT;
      i++)
  {

    rainDrops[i].column =
        random8(WIDTH);

    rainDrops[i].row =
        random8(HEIGHT);

    rainDrops[i].speed =
        random8(1, 4);
  }
}

void effectRain()
{

  static uint32_t lastMove = 0;

  uint32_t now = millis();

  // ----------------------------------------------------------
  // Dark blue atmosphere
  // ----------------------------------------------------------

  fadeToBlackBy(
      leds,
      NUM_LEDS,
      55);

  // ----------------------------------------------------------
  // Move drops
  // ----------------------------------------------------------

  if (
      now - lastMove >= 65)
  {

    lastMove = now;

    for (
        uint8_t i = 0;
        i < RAIN_COUNT;
        i++)
    {

      RainDrop &drop =
          rainDrops[i];

      drop.row--;

      // Respawn at the top.

      if (drop.row < 0)
      {

        drop.row =
            HEIGHT - 1 +
            random8(0, 3);

        drop.column =
            random8(WIDTH);

        drop.speed =
            random8(1, 4);
      }
    }
  }

  // ----------------------------------------------------------
  // Draw drops
  // ----------------------------------------------------------

  for (
      uint8_t i = 0;
      i < RAIN_COUNT;
      i++)
  {

    RainDrop &drop =
        rainDrops[i];

    if (
        drop.row >= 0 &&
        drop.row < HEIGHT)
    {

      pixel(
          drop.column,
          drop.row) += CRGB(70,
                            150,
                            255);

      // Trail above falling drop.

      if (
          drop.row + 1 < HEIGHT)
      {

        pixel(
            drop.column,
            drop.row + 1) += CRGB(15,
                                  50,
                                  110);
      }

      if (
          drop.row + 2 < HEIGHT)
      {

        pixel(
            drop.column,
            drop.row + 2) += CRGB(5,
                                  20,
                                  45);
      }
    }
  }
}

// ============================================================
// 3. LIGHTNING STORM
// ============================================================
//
// Moving blue-gray storm clouds with vertical lightning
// bolts.
//
// Lightning flashes repeatedly, giving a more natural
// electrical appearance.
//
// ============================================================

void effectLightning()
{

  uint32_t now = millis();

  // ----------------------------------------------------------
  // Storm cloud background
  // ----------------------------------------------------------

  for (
      uint8_t x = 0;
      x < WIDTH;
      x++)
  {

    for (
        uint8_t y = 0;
        y < HEIGHT;
        y++)
    {

      uint8_t cloud =
          inoise8(
              x * 65 + now / 20,
              y * 45,
              now / 25);

      uint8_t brightness =
          map(
              cloud,
              0,
              255,
              4,
              48);

      pixel(x, y) =
          CRGB(
              brightness / 5,
              brightness / 3,
              brightness);
    }
  }

  // ----------------------------------------------------------
  // Start new lightning sequence
  // ----------------------------------------------------------

  if (
      lightningFlashCount == 0 &&
      now >= nextLightning)
  {

    lightningColumn =
        random8(WIDTH);

    lightningFlashCount =
        random8(2, 5);

    lightningFlashUntil =
        now + random16(25, 70);

    nextLightning =
        now + random16(
                  1200,
                  4500);
  }

  // ----------------------------------------------------------
  // Draw lightning
  // ----------------------------------------------------------

  if (
      lightningFlashCount > 0)
  {

    if (
        now < lightningFlashUntil)
    {

      int column =
          lightningColumn;

      for (
          int y = HEIGHT - 1;
          y >= 0;
          y--)
      {

        // Bolt wanders left/right.

        if (
            random8() < 70)
        {

          column +=
              random8(2)
                  ? 1
                  : -1;

          column =
              wrapColumn(column);
        }

        pixel(
            column,
            y) =
            CRGB(
                220,
                235,
                255);

        // Glow around bolt.

        pixel(
            wrapColumn(column - 1),
            y) +=
            CRGB(
                50,
                60,
                100);

        pixel(
            wrapColumn(column + 1),
            y) +=
            CRGB(
                50,
                60,
                100);
      }
    }
    else
    {

      lightningFlashCount--;

      if (
          lightningFlashCount > 0)
      {

        lightningFlashUntil =
            now +
            random16(
                30,
                100);
      }
    }
  }
}

// ============================================================
// 4. FIRE
// ============================================================
//
// 2D cylindrical fire.
//
// Heat originates at the bottom and rises through noise.
//
// ============================================================

void effectFire()
{

  uint32_t now = millis();

  for (
      uint8_t x = 0;
      x < WIDTH;
      x++)
  {

    for (
        uint8_t y = 0;
        y < HEIGHT;
        y++)
    {

      // ------------------------------------------------------
      // Noise field
      // ------------------------------------------------------

      uint8_t noise =
          inoise8(
              x * 65,
              y * 45 -
                  now / 8,
              now / 6);

      // ------------------------------------------------------
      // Bottom should be hottest.
      // ------------------------------------------------------

      uint8_t verticalHeat =
          map(
              y,
              0,
              HEIGHT - 1,
              255,
              25);

      uint8_t heat =
          scale8(
              noise,
              verticalHeat);

      heat =
          qadd8(
              heat,
              scale8(
                  verticalHeat,
                  90));

      CRGB color =
          HeatColor(heat);

      // Make flame more orange/red and less yellow-white.

      color.g =
          scale8(
              color.g,
              180);

      pixel(x, y) =
          color;
    }
  }
}

// ============================================================
// 5. PLASMA
// ============================================================
//
// Several sine waves intersect in two dimensions.
//
// Because columns wrap, plasma appears continuous around
// the entire globe.
//
// ============================================================

void effectPlasma()
{

  uint32_t now =
      millis();

  for (
      uint8_t x = 0;
      x < WIDTH;
      x++)
  {

    for (
        uint8_t y = 0;
        y < HEIGHT;
        y++)
    {

      uint8_t wave1 =
          sin8(
              x * 30 +
              now / 8);

      uint8_t wave2 =
          sin8(
              y * 22 -
              now / 11);

      uint8_t wave3 =
          sin8(
              (x + y) * 18 +
              now / 15);

      uint8_t wave4 =
          sin8(
              (x * 17) -
              (y * 15) +
              now / 20);

      uint8_t value =
          ((
               uint16_t)wave1 +
           wave2 +
           wave3 +
           wave4) /
          4;

      uint8_t hue =
          value +
          now / 20;

      pixel(x, y) =
          CHSV(
              hue,
              245,
              255);
    }
  }
}

// ============================================================
// 6. COMETS
// ============================================================
//
// Several colored points orbit diagonally around the globe.
//
// Each comet moves around the circumference and vertically.
// It wraps horizontally and bounces vertically.
//
// ============================================================

void initializeComets()
{

  for (
      uint8_t i = 0;
      i < COMET_COUNT;
      i++)
  {

    comets[i].column =
        random(
            0,
            WIDTH * 100) /
        100.0f;

    comets[i].row =
        random(
            0,
            HEIGHT * 100) /
        100.0f;

    comets[i].columnSpeed =
        random(
            8,
            25) /
        100.0f;

    if (
        random8() & 1)
    {

      comets[i].columnSpeed *= -1;
    }

    comets[i].rowSpeed =
        random(
            4,
            15) /
        100.0f;

    if (
        random8() & 1)
    {

      comets[i].rowSpeed *= -1;
    }

    comets[i].hue =
        random8();
  }
}

void effectComets()
{

  fadeToBlackBy(
      leds,
      NUM_LEDS,
      32);

  for (
      uint8_t i = 0;
      i < COMET_COUNT;
      i++)
  {

    Comet &comet =
        comets[i];

    // --------------------------------------------------------
    // Move
    // --------------------------------------------------------

    comet.column +=
        comet.columnSpeed;

    comet.row +=
        comet.rowSpeed;

    // --------------------------------------------------------
    // Wrap horizontally
    // --------------------------------------------------------

    if (
        comet.column >= WIDTH)
    {

      comet.column -= WIDTH;
    }

    if (
        comet.column < 0)
    {

      comet.column += WIDTH;
    }

    // --------------------------------------------------------
    // Bounce vertically
    // --------------------------------------------------------

    if (
        comet.row >= HEIGHT - 1)
    {

      comet.row =
          HEIGHT - 1;

      comet.rowSpeed *= -1;
    }

    if (
        comet.row <= 0)
    {

      comet.row =
          0;

      comet.rowSpeed *= -1;
    }

    // --------------------------------------------------------
    // Draw head
    // --------------------------------------------------------

    int x =
        round(comet.column);

    int y =
        round(comet.row);

    x =
        wrapColumn(x);

    pixel(
        x,
        y) +=
        CHSV(
            comet.hue,
            190,
            255);

    // --------------------------------------------------------
    // Soft neighboring glow
    // --------------------------------------------------------

    pixel(
        wrapColumn(x - 1),
        y) +=
        CHSV(
            comet.hue,
            220,
            100);

    pixel(
        wrapColumn(x + 1),
        y) +=
        CHSV(
            comet.hue,
            220,
            100);

    if (
        y > 0)
    {

      pixel(
          x,
          y - 1) +=
          CHSV(
              comet.hue,
              230,
              90);
    }

    if (
        y < HEIGHT - 1)
    {

      pixel(
          x,
          y + 1) +=
          CHSV(
              comet.hue,
              230,
              90);
    }

    // Slowly evolve color.

    comet.hue++;
  }
}