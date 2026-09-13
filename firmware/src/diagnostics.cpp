#include <Arduino.h>
#include <FastLED.h>

// ============================================================
// HARDWARE
// ============================================================

constexpr uint8_t LED_PIN = 4;
constexpr uint8_t BUTTON_PIN = 3;

constexpr uint8_t WIDTH = 12;
constexpr uint8_t HEIGHT = 10;

constexpr uint16_t NUM_LEDS = WIDTH * HEIGHT;

constexpr uint8_t BRIGHTNESS = 150;
constexpr uint16_t MAX_MILLIAMPS = 2200;

constexpr uint16_t FRAME_MS = 20;

// ============================================================
// BUTTON
// ============================================================

constexpr uint32_t LONG_PRESS_MS = 800;
constexpr uint32_t DEBOUNCE_MS = 30;

bool ledsEnabled = true;

bool lastButtonReading = HIGH;
bool stableButtonState = HIGH;

uint32_t lastDebounceTime = 0;
uint32_t pressStartTime = 0;

bool longPressHandled = false;

// ============================================================
// LED ARRAY
// ============================================================

CRGB leds[NUM_LEDS];

// ============================================================
// SPHERICAL MAPPING
// ============================================================
//
// x = column around sphere
// y = bottom -> top
//
// Serpentine:
//
// column 0 = bottom -> top
// column 1 = top -> bottom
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

  if (x & 1)
  {
    return x * HEIGHT + (HEIGHT - 1 - y);
  }

  return x * HEIGHT + y;
}

CRGB &pixel(int x, int y)
{
  while (x < 0)
  {
    x += WIDTH;
  }

  while (x >= WIDTH)
  {
    x -= WIDTH;
  }

  y = constrain(y, 0, HEIGHT - 1);

  return leds[XY((uint8_t)x, (uint8_t)y)];
}

// ============================================================
// MODES
// ============================================================

enum Mode : uint8_t
{
  SKY_BLUE,
  DEEP_RED,
  SOFT_ORANGE,
  PURPLE_HAZE,

  LIGHTNING_STORM,
  PLASMA_VORTEX,
  METEOR_STORM,
  HELIX,
  PULSE_RINGS,
  SUPERNOVA,

  MOONLIGHT_DRIFT,
  DEEP_OCEAN_GLOW,

  MODE_COUNT
};

Mode currentMode = SKY_BLUE;

const char *modeNames[] = {
    "Sky Blue",
    "Deep Red",
    "Soft Orange",
    "Purple Haze",

    "Lightning Storm",
    "Plasma Vortex",
    "Meteor Storm",
    "Helix",
    "Pulse Rings",
    "Supernova",

    "Moonlight Drift",
    "Deep Ocean Glow"};

// ============================================================
// METEOR STATE
// ============================================================

struct Meteor
{
  float x;
  float y;

  float vx;
  float vy;

  uint8_t hue;
};

constexpr uint8_t METEOR_COUNT = 5;

Meteor meteors[METEOR_COUNT];

// ============================================================
// LIGHTNING STATE
// ============================================================

uint32_t nextLightningTime = 0;
uint32_t lightningStarted = 0;

uint8_t lightningStage = 0;
uint8_t lightningColumn = 0;

// ============================================================
// FORWARD DECLARATIONS
// ============================================================

void renderCurrentMode();

void lightningStorm();
void plasmaVortex();
void meteorStorm();
void helix();
void pulseRings();
void supernova();

void moonlightDrift();
void deepOceanGlow();

void initializeMeteors();

void nextMode();
void togglePower();

void handleButton();

void printCurrentMode();

// ============================================================
// SERIAL
// ============================================================

void printCurrentMode()
{
  Serial.println();

  Serial.print("Mode ");
  Serial.print((int)currentMode + 1);

  Serial.print("/");
  Serial.print((int)MODE_COUNT);

  Serial.print(": ");
  Serial.println(modeNames[currentMode]);
}

// ============================================================
// SETUP
// ============================================================

void setup()
{
  Serial.begin(115200);

  pinMode(
      BUTTON_PIN,
      INPUT_PULLUP);

  FastLED.addLeds<WS2812B, LED_PIN, RGB>(
             leds,
             NUM_LEDS)
      .setCorrection(TypicalLEDStrip);

  FastLED.setBrightness(BRIGHTNESS);

  FastLED.setMaxPowerInVoltsAndMilliamps(
      5,
      MAX_MILLIAMPS);

  FastLED.clear(true);

  random16_set_seed(micros());

  initializeMeteors();

  nextLightningTime =
      millis() +
      random16(1000, 3500);

  Serial.println();
  Serial.println("Sphere Button / Effect Test");
  Serial.println("144 LEDs | 12 x 12");
  Serial.println("RGB color order");
  Serial.println();
  Serial.println("Short press: next mode");
  Serial.println("Long press: LEDs on/off");

  printCurrentMode();
}

// ============================================================
// LOOP
// ============================================================

void loop()
{
  handleButton();

  if (ledsEnabled)
  {
    renderCurrentMode();

    FastLED.show();
  }

  delay(FRAME_MS);
}

// ============================================================
// BUTTON HANDLING
// ============================================================

void handleButton()
{
  bool reading =
      digitalRead(BUTTON_PIN);

  if (reading != lastButtonReading)
  {
    lastDebounceTime = millis();
  }

  if (
      millis() - lastDebounceTime >
      DEBOUNCE_MS)
  {
    if (reading != stableButtonState)
    {
      stableButtonState = reading;

      // ------------------------------------
      // PRESSED
      // ------------------------------------

      if (stableButtonState == LOW)
      {
        pressStartTime = millis();
        longPressHandled = false;
      }

      // ------------------------------------
      // RELEASED
      // ------------------------------------

      else
      {
        uint32_t pressDuration =
            millis() - pressStartTime;

        if (
            !longPressHandled &&
            pressDuration < LONG_PRESS_MS)
        {
          nextMode();
        }
      }
    }
  }

  // ----------------------------------------
  // LONG PRESS
  // ----------------------------------------

  if (
      stableButtonState == LOW &&
      !longPressHandled &&
      millis() - pressStartTime >= LONG_PRESS_MS)
  {
    togglePower();

    longPressHandled = true;
  }

  lastButtonReading = reading;
}

// ============================================================
// NEXT MODE
// ============================================================

void nextMode()
{
  currentMode = static_cast<Mode>(
      (currentMode + 1) %
      MODE_COUNT);

  FastLED.clear();

  if (currentMode == METEOR_STORM)
  {
    initializeMeteors();
  }

  if (currentMode == LIGHTNING_STORM)
  {
    lightningStage = 0;

    nextLightningTime =
        millis() +
        random16(700, 2500);
  }

  printCurrentMode();
}

// ============================================================
// POWER TOGGLE
// ============================================================

void togglePower()
{
  ledsEnabled =
      !ledsEnabled;

  if (!ledsEnabled)
  {
    FastLED.clear();
    FastLED.show();

    Serial.println("LEDs: OFF");
  }

  else
  {
    Serial.println("LEDs: ON");

    printCurrentMode();
  }
}

// ============================================================
// RENDER MODE
// ============================================================

void renderCurrentMode()
{
  switch (currentMode)
  {

    // --------------------------------------------------------
    // SOLID COLORS
    // --------------------------------------------------------

  case SKY_BLUE:
    fill_solid(
        leds,
        NUM_LEDS,
        CRGB(70, 170, 255));
    break;

  case DEEP_RED:
    fill_solid(
        leds,
        NUM_LEDS,
        CRGB(150, 5, 8));
    break;

  case SOFT_ORANGE:
    fill_solid(
        leds,
        NUM_LEDS,
        CRGB(255, 95, 28));
    break;

  case PURPLE_HAZE:
    fill_solid(
        leds,
        NUM_LEDS,
        CRGB(125, 45, 180));
    break;

    // --------------------------------------------------------
    // EFFECTS
    // --------------------------------------------------------

  case LIGHTNING_STORM:
    lightningStorm();
    break;

  case PLASMA_VORTEX:
    plasmaVortex();
    break;

  case METEOR_STORM:
    meteorStorm();
    break;

  case HELIX:
    helix();
    break;

  case PULSE_RINGS:
    pulseRings();
    break;

  case SUPERNOVA:
    supernova();
    break;

  case MOONLIGHT_DRIFT:
    moonlightDrift();
    break;

  case DEEP_OCEAN_GLOW:
    deepOceanGlow();
    break;

  default:
    break;
  }
}

// ============================================================
// LIGHTNING STORM
// ============================================================
//
// Dark storm-blue background.
//
// A flash begins at a random column and branches
// vertically through nearby columns.
//
// Multiple rapid flash stages mimic real lightning.
//
// ============================================================

void lightningStorm()
{
  uint32_t now = millis();

  // Dark storm clouds.
  for (uint8_t x = 0; x < WIDTH; x++)
  {
    for (uint8_t y = 0; y < HEIGHT; y++)
    {
      uint8_t cloud =
          inoise8(
              x * 45,
              y * 45,
              now / 20);

      pixel(x, y) =
          CRGB(
              0,
              2 + cloud / 32,
              8 + cloud / 12);
    }
  }

  // Start a new strike.
  if (
      lightningStage == 0 &&
      now >= nextLightningTime)
  {
    lightningColumn =
        random8(WIDTH);

    lightningStarted =
        now;

    lightningStage = 1;
  }

  if (lightningStage > 0)
  {
    uint32_t elapsed =
        now -
        lightningStarted;

    bool flashOn = false;
    uint8_t power = 0;

    // rapid flicker pattern
    if (elapsed < 40)
    {
      flashOn = true;
      power = 220;
    }

    else if (elapsed < 80)
    {
      flashOn = false;
    }

    else if (elapsed < 120)
    {
      flashOn = true;
      power = 255;
    }

    else if (elapsed < 170)
    {
      flashOn = false;
    }

    else if (elapsed < 220)
    {
      flashOn = true;
      power = 150;
    }

    else
    {
      lightningStage = 0;

      nextLightningTime =
          now +
          random16(
              1000,
              4500);

      return;
    }

    if (flashOn)
    {
      int x =
          lightningColumn;

      for (int y = HEIGHT - 1; y >= 0; y--)
      {

        // Slight random zig-zag.
        if (random8() < 70)
        {
          x += random8(3) - 1;
        }

        pixel(x, y) +=
            CRGB(
                power,
                power,
                255);

        // Small halo.
        pixel(x - 1, y) +=
            CRGB(
                power / 7,
                power / 7,
                power / 4);

        pixel(x + 1, y) +=
            CRGB(
                power / 7,
                power / 7,
                power / 4);

        // Occasional branch.
        if (
            y > 1 &&
            random8() < 45)
        {
          int bx =
              x +
              ((random8() & 1)
                   ? 1
                   : -1);

          pixel(bx, y - 1) +=
              CRGB(
                  power / 2,
                  power / 2,
                  power);
        }
      }
    }
  }
}

// ============================================================
// PLASMA VORTEX
// ============================================================

void plasmaVortex()
{
  uint32_t now = millis();

  for (uint8_t x = 0; x < WIDTH; x++)
  {
    for (uint8_t y = 0; y < HEIGHT; y++)
    {

      uint8_t w1 =
          sin8(
              x * 22 +
              now / 7);

      uint8_t w2 =
          sin8(
              x * 37 -
              now / 11);

      uint8_t w3 =
          sin8(
              y * 28 +
              now / 9);

      uint8_t w4 =
          sin8(
              y * 41 -
              now / 14);

      uint8_t w5 =
          sin8(
              x * 19 +
              y * 23 +
              now / 12);

      uint8_t w6 =
          sin8(
              x * 31 -
              y * 17 -
              now / 17);

      uint16_t combined =
          (uint16_t)w1 +
          (uint16_t)w2 +
          (uint16_t)w3 +
          (uint16_t)w4 +
          (uint16_t)w5 +
          (uint16_t)w6;

      uint8_t plasma =
          combined / 6;

      pixel(x, y) =
          CHSV(
              plasma +
                  x * 5 +
                  y * 11 +
                  now / 18,

              245,

              115 +
                  scale8(
                      plasma,
                      140));
    }
  }
}

// ============================================================
// METEOR STORM
// ============================================================

void initializeMeteors()
{
  for (uint8_t i = 0; i < METEOR_COUNT; i++)
  {
    meteors[i].x =
        random16(
            WIDTH * 100) /
        100.0f;

    meteors[i].y =
        random16(
            HEIGHT * 100) /
        100.0f;

    meteors[i].vx =
        random16(
            10,
            30) /
        100.0f;

    if (random8() & 1)
    {
      meteors[i].vx *= -1;
    }

    meteors[i].vy =
        random16(
            5,
            18) /
        100.0f;

    if (random8() & 1)
    {
      meteors[i].vy *= -1;
    }

    meteors[i].hue =
        random8();
  }
}

void meteorStorm()
{
  fadeToBlackBy(
      leds,
      NUM_LEDS,
      28);

  for (uint8_t i = 0; i < METEOR_COUNT; i++)
  {
    Meteor &m =
        meteors[i];

    m.x += m.vx;
    m.y += m.vy;

    if (m.x >= WIDTH)
    {
      m.x -= WIDTH;
    }

    if (m.x < 0)
    {
      m.x += WIDTH;
    }

    if (m.y >= HEIGHT - 1)
    {
      m.y =
          HEIGHT - 1;

      m.vy *= -1;
    }

    if (m.y <= 0)
    {
      m.y = 0;

      m.vy *= -1;
    }

    int x =
        round(m.x);

    int y =
        round(m.y);

    pixel(x, y) +=
        CHSV(
            m.hue,
            110,
            255);

    pixel(x - 1, y) +=
        CHSV(
            m.hue,
            220,
            110);

    pixel(x + 1, y) +=
        CHSV(
            m.hue,
            220,
            110);

    if (y > 0)
    {
      pixel(x, y - 1) +=
          CHSV(
              m.hue,
              230,
              75);
    }

    if (y < HEIGHT - 1)
    {
      pixel(x, y + 1) +=
          CHSV(
              m.hue,
              230,
              75);
    }

    m.hue++;
  }
}

// ============================================================
// HELIX
// ============================================================

void helix()
{
  uint32_t now = millis();

  fill_solid(
      leds,
      NUM_LEDS,
      CRGB(1, 1, 3));

  for (uint8_t x = 0; x < WIDTH; x++)
  {
    for (uint8_t y = 0; y < HEIGHT; y++)
    {

      uint8_t wave =
          sin8(
              x * (256 / WIDTH) +
              y * 22 +
              now / 10);

      uint8_t brightness =
          qsub8(
              scale8(
                  wave,
                  wave),
              120);

      pixel(x, y) +=
          CHSV(
              now / 20 +
                  y * 12,

              220,

              brightness);
    }
  }
}

// ============================================================
// PULSE RINGS
// ============================================================

void pulseRings()
{
  uint32_t now = millis();

  fill_solid(
      leds,
      NUM_LEDS,
      CRGB(2, 2, 5));

  uint8_t centerY =
      beatsin8(
          5,
          2,
          HEIGHT - 3);

  for (uint8_t x = 0; x < WIDTH; x++)
  {
    for (uint8_t y = 0; y < HEIGHT; y++)
    {

      uint8_t distance =
          abs(
              (int)y -
              (int)centerY);

      uint8_t ring =
          sin8(
              distance * 48 -
              now / 8);

      ring =
          qsub8(
              scale8(
                  ring,
                  ring),
              100);

      pixel(x, y) +=
          CHSV(
              now / 18 +
                  x * 12,

              230,

              ring);
    }
  }
}

// ============================================================
// SUPERNOVA
// ============================================================

void supernova()
{
  uint32_t now = millis();

  uint16_t cycle =
      now % 5000;

  uint8_t expansion =
      map(
          cycle,
          0,
          4999,
          0,
          255);

  for (uint8_t x = 0; x < WIDTH; x++)
  {
    for (uint8_t y = 0; y < HEIGHT; y++)
    {

      int cy =
          abs(
              (int)y -
              (HEIGHT / 2));

      uint8_t angular =
          x * (256 / WIDTH);

      uint8_t radius =
          cy * 25 +
          sin8(
              angular +
              now / 15) /
              5;

      int difference =
          abs(
              (int)radius -
              (int)expansion);

      int shellValue =
          255 -
          difference * 8;

      uint8_t shell =
          (uint8_t)constrain(
              shellValue,
              0,
              255);

      uint8_t hue =
          map(
              expansion,
              0,
              255,
              30,
              180);

      pixel(x, y) =
          CHSV(
              hue,
              200,
              shell);

      if (
          cycle < 450 &&
          cy <= 1)
      {
        uint8_t hot =
            map(
                cycle,
                0,
                450,
                255,
                0);

        pixel(x, y) +=
            CRGB(
                hot,
                hot,
                hot);
      }
    }
  }
}

// ============================================================
// MOONLIGHT DRIFT
// ============================================================
//
// Mellow.
//
// Slow dark-room blue/lavender clouds with very gradual
// movement and gentle brightness changes.
//
// ============================================================

void moonlightDrift()
{
  uint32_t now = millis();

  static const CRGBPalette16 moonPalette =
      CRGBPalette16(
          CRGB(0, 2, 10),
          CRGB(2, 6, 20),
          CRGB(5, 12, 35),
          CRGB(10, 20, 55),

          CRGB(18, 30, 80),
          CRGB(30, 40, 105),
          CRGB(45, 45, 125),
          CRGB(65, 50, 140),

          CRGB(75, 55, 145),
          CRGB(60, 50, 135),
          CRGB(45, 45, 120),
          CRGB(28, 38, 100),

          CRGB(15, 27, 75),
          CRGB(8, 18, 50),
          CRGB(4, 10, 30),
          CRGB(1, 4, 15));

  uint8_t breathe =
      beatsin8(
          3,
          90,
          170);

  for (uint8_t x = 0; x < WIDTH; x++)
  {
    for (uint8_t y = 0; y < HEIGHT; y++)
    {

      uint8_t n =
          inoise8(
              x * 38 +
                  now / 35,

              y * 38 +
                  now / 55,

              now / 45);

      uint8_t brightness =
          scale8(
              45 +
                  scale8(
                      n,
                      105),
              breathe);

      pixel(x, y) =
          ColorFromPalette(
              moonPalette,
              n,
              brightness,
              LINEARBLEND);
    }
  }
}

// ============================================================
// DEEP OCEAN GLOW
// ============================================================
//
// Very slow teal/navy movement.
//
// Intended as a low-key ambient dark-room mode.
//
// ============================================================

void deepOceanGlow()
{
  uint32_t now = millis();

  static const CRGBPalette16 oceanPalette =
      CRGBPalette16(
          CRGB(0, 1, 5),
          CRGB(0, 3, 12),
          CRGB(0, 6, 20),
          CRGB(0, 10, 30),

          CRGB(0, 18, 42),
          CRGB(0, 28, 55),
          CRGB(0, 40, 65),
          CRGB(0, 55, 72),

          CRGB(0, 70, 78),
          CRGB(0, 62, 75),
          CRGB(0, 48, 68),
          CRGB(0, 34, 58),

          CRGB(0, 23, 46),
          CRGB(0, 14, 32),
          CRGB(0, 8, 20),
          CRGB(0, 3, 10));

  for (uint8_t x = 0; x < WIDTH; x++)
  {
    for (uint8_t y = 0; y < HEIGHT; y++)
    {

      uint8_t n1 =
          inoise8(
              x * 44,
              y * 36,
              now / 35);

      uint8_t wave =
          sin8(
              x * 18 +
              y * 8 +
              now / 40);

      uint16_t combined =
          (uint16_t)n1 +
          (uint16_t)wave;

      uint8_t index =
          combined / 2;

      uint8_t brightness =
          45 +
          scale8(
              index,
              100);

      pixel(x, y) =
          ColorFromPalette(
              oceanPalette,
              index,
              brightness,
              LINEARBLEND);
    }
  }
}