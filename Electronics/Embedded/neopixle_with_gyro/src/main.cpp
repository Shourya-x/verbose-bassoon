#include <Adafruit_NeoPixel.h>

// === Pin Setup ===
#define JOY_X A0
#define JOY_Y A1
#define LED_PIN 6
#define NUM_LEDS 3

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

// Z value tracker
uint8_t blue = 0;
unsigned long lastZUpdate = 0;
const unsigned long zInterval = 150; // ms

void setup() {
  strip.begin();
  strip.setBrightness(30);  // Low brightness
  strip.show();
  randomSeed(analogRead(A2)); // Seed RNG
}

void loop() {
  int xVal = analogRead(JOY_X); // 0 to 1023
  int yVal = analogRead(JOY_Y); // 0 to 1023

  uint8_t red   = map(xVal, 0, 1023, 0, 255);
  uint8_t green = map(yVal, 0, 1023, 0, 255);

  // If joystick is moved from center, update blue randomly
  if (abs(xVal - 512) > 10 || abs(yVal - 512) > 10) {
    if (millis() - lastZUpdate > zInterval) {
      blue = random(0, 256);
      lastZUpdate = millis();
    }
  }

  // Set all 3 LEDs to the same color (kaleidoscope effect)
  for (int i = 0; i < 4; i++) {
    strip.setPixelColor(i, strip.Color(red, green, blue));
  }

  strip.show();
  delay(20);  // Smooth transition
}
