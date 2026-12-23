#include <Arduino.h>
#include <Control_Surface.h>
#include <FastLED.h>

const uint8_t TOUCH_PINS[7] = {1, 2, 3, 4, 5, 6, 7};

const uint8_t SW1_PIN = 13;
const uint8_t SW2_PIN = 44;
const uint8_t SW3_PIN = 43;

const uint8_t ENC_A_PIN = 11;
const uint8_t ENC_B_PIN = 12;

const uint8_t SLIDE1_PIN = 8;
const uint8_t SLIDE2_PIN = 9;

const uint8_t LED_PIN = 10;
#define NUM_LEDS 3

const uint8_t TOUCH_NOTES[7] = {60, 62, 64, 65, 67, 69, 71};

const uint32_t TOUCH_THRESHOLD = 35000;
bool touchActive[7] = {false};

CRGB leds[NUM_LEDS];

USBMIDI_Interface midi;

NoteButton buttons[] = {
  {SW1_PIN, {48, Channel_1}},
  {SW2_PIN, {50, Channel_1}},
  {SW3_PIN, {52, Channel_1}},
};

CCRotaryEncoder encoder = {
  {ENC_A_PIN, ENC_B_PIN},
  {16, Channel_1},
  1,
  4,
};

CCPotentiometer sliders[] = {
  {SLIDE1_PIN, {1, Channel_1}},
  {SLIDE2_PIN, {7, Channel_1}},
};

void setup() {
  FastLED.addLeds<SK6812, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(50);
  fill_solid(leds, NUM_LEDS, CRGB::Blue);
  FastLED.show();

  Control_Surface.begin();
}

void loop() {
  Control_Surface.loop();

  bool anyTouched = false;
  for (uint8_t i = 0; i < 7; i++) {
    uint32_t val = touchRead(TOUCH_PINS[i]);

    if (val > TOUCH_THRESHOLD && !touchActive[i]) {
      touchActive[i] = true;
      midi.sendNoteOn({TOUCH_NOTES[i], Channel_1}, 127);
    } 
    else if (val <= TOUCH_THRESHOLD && touchActive[i]) {
      touchActive[i] = false;
      midi.sendNoteOff({TOUCH_NOTES[i], Channel_1}, 0);
    }

    if (touchActive[i]) anyTouched = true;
  }

  if (anyTouched) {
    fill_solid(leds, NUM_LEDS, CRGB::Cyan);
  } else {
    fill_solid(leds, NUM_LEDS, CRGB::Purple);
  }
  FastLED.show();
}
