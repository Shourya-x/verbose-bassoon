#include <Adafruit_NeoPixel.h>

#define PIN 3
#define NUMPIXELS 1

Adafruit_NeoPixel pixels = Adafruit_NeoPixel(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  pixels.begin(); // This initializes the NeoPixel library.
}

void loop() {
  // pixels.Color expects an RGB value from 0,0,0 to 255,255,255
  pixels.setPixelColor(0, pixels.Color(0, 0, 0));
  pixels.show();
}
