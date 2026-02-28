#include <Stepper.h>
const int stepsPerRevolution = 2048;
Stepper feederMotor(stepsPerRevolution, 8, 10, 9, 11);
// 5 seconds for testing
const unsigned long FEED_INTERVAL = 5000; // change this to 28800000UL; for 8 hours 
unsigned long lastFeedTime = 0;
void setup() {
  feederMotor.setSpeed(10);
}
void loop() {
  unsigned long currentTime = millis();

  if (currentTime - lastFeedTime >= FEED_INTERVAL) {
    feedFish();
    lastFeedTime = currentTime;
  }
}
void feedFish() {
  feederMotor.step(146);
}
