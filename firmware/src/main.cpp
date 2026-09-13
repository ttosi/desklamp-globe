#include <Arduino.h>
#include <FastLED.h>

#include "ble_control.h"
#include "cylindrical_map.h"
#include "effects/effect_engine.h"
#include "lamp_config.h"
#include "lamp_state.h"

const char *sceneName(Scene scene);

namespace {
constexpr uint8_t BUTTON_PIN = 3;
constexpr uint32_t LONG_PRESS_MS = 800;
constexpr uint32_t DEBOUNCE_MS = 30;

CRGB leds[LampConfig::LED_COUNT];
CylindricalMap ledMap(leds, LampConfig::COLUMNS, LampConfig::ROWS);
EffectEngine effects(ledMap);
LampState state;
BleControl ble;

bool lastReading = HIGH;
bool stableState = HIGH;
uint32_t debounceAt = 0;
uint32_t pressedAt = 0;
bool longPressHandled = false;
bool previousPowerState = true;

void printEffect() {
  Serial.print("Effect: ");
  Serial.print(static_cast<uint8_t>(state.scene()));
  Serial.print(" - ");
  Serial.println(sceneName(state.scene()));
}

void handleButton() {
  const bool reading = digitalRead(BUTTON_PIN);
  const uint32_t now = millis();
  if (reading != lastReading) debounceAt = now;

  if (now - debounceAt > DEBOUNCE_MS && reading != stableState) {
    stableState = reading;
    if (stableState == LOW) {
      pressedAt = now;
      longPressHandled = false;
    } else if (!longPressHandled && state.powerOn() &&
               now - pressedAt < LONG_PRESS_MS) {
      static constexpr Scene buttonOrder[] = {
          Scene::SkyBlue, Scene::DeepRed, Scene::SoftOrange, Scene::PurpleHaze,
          Scene::Lightning, Scene::Plasma, Scene::Meteor, Scene::Helix,
          Scene::PulseRings, Scene::TravelingRing, Scene::MoonlightDrift,
          Scene::DeepOceanGlow, Scene::HauntedEmbers, Scene::WitchingHour,
          Scene::CandyCaneTwinkle, Scene::ChristmasGlow};
      uint8_t current = 0;
      for (uint8_t i = 0; i < sizeof(buttonOrder) / sizeof(buttonOrder[0]); ++i)
        if (buttonOrder[i] == state.scene()) current = i;
      state.setScene(buttonOrder[(current + 1) % (sizeof(buttonOrder) / sizeof(buttonOrder[0]))]);
      FastLED.clear();
      printEffect();
    }
  }

  if (stableState == LOW && !longPressHandled && now - pressedAt >= LONG_PRESS_MS) {
    state.setPower(!state.powerOn());
    longPressHandled = true;
    if (!state.powerOn()) {
      FastLED.clear(true);
      Serial.println("LEDs: OFF");
    } else {
      Serial.println("LEDs: ON");
      printEffect();
    }
  }
  lastReading = reading;
}
} // namespace

const char *sceneName(Scene scene) {
  static const char *names[] = {
      "Solid Red", "Solid Green", "Solid Blue", "Lightning Storm",
      "Plasma Vortex", "Sky Blue", "Deep Red", "Soft Orange", "Purple Haze",
      "Meteor Storm", "Helix", "Pulse Rings", "Traveling Ring",
      "Moonlight Drift", "Deep Ocean Glow", "Haunted Embers", "Witching Hour",
      "Candy Cane Twinkle", "Christmas Glow"};
  const uint8_t index = static_cast<uint8_t>(scene);
  return index < static_cast<uint8_t>(Scene::Count) ? names[index] : "Unknown";
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  FastLED.addLeds<WS2812B, LampConfig::LED_PIN, RGB>(leds, LampConfig::LED_COUNT)
      .setCorrection(TypicalLEDStrip);
  FastLED.setBrightness(LampConfig::DEFAULT_BRIGHTNESS);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, LampConfig::POWER_LIMIT_MILLIAMPS);
  FastLED.clear(true);

  random16_set_seed(micros());
  state.begin();
  previousPowerState = state.powerOn();
  FastLED.setBrightness(state.brightness());
  effects.begin();
  ble.begin(state);

  Serial.println("DeskLamp Globe firmware");
  Serial.println("120 LEDs | 12 x 10 | RGB color order");
  Serial.println("Short press: next effect | Long press: LEDs on/off");
  printEffect();
}

void loop() {
  handleButton();
  if (ble.process(state)) FastLED.setBrightness(state.brightness());
  if (previousPowerState && !state.powerOn()) FastLED.clear(true);
  previousPowerState = state.powerOn();
  if (state.powerOn()) {
    effects.render(state.scene(), millis());
    FastLED.show();
  }
  delay(LampConfig::FRAME_INTERVAL_MS);
}
