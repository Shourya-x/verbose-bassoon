#include <Wire.h>
#include <ADXL345_WE.h>

#define ADXL345_I2CADDR 0x53
const int int2Pin = 2;

volatile bool freeFallDetected = false;
bool impactDetected = false;

ADXL345_WE myAcc = ADXL345_WE(ADXL345_I2CADDR);

void setup() {
  Wire.begin();
  Serial.begin(115200);

  if(!myAcc.init()){
    Serial.println("ADXL345 not connected!");
    while(1);
  }

  myAcc.setDataRate(ADXL345_DATA_RATE_100);  // Faster for impact
  myAcc.setRange(ADXL345_RANGE_16G);         // Bigger range for high shocks

  // Free fall: < 0.4g for at least 100 ms
  myAcc.setFreeFallThresholds(0.4, 100);
  myAcc.setInterrupt(ADXL345_FREEFALL, INT_PIN_2);

  attachInterrupt(digitalPinToInterrupt(int2Pin), freeFallISR, RISING);
  myAcc.readAndClearInterrupts();

  Serial.println("Ready for free fall & impact detection...");
}

void loop() {
  xyzFloat g;
  myAcc.getGValues(&g);

  if (freeFallDetected) {
    Serial.println("Free Fall Detected! Waiting for impact...");
    
    // Look for sudden spike in g-force
    unsigned long start = millis();
    while (millis() - start < 2000) { // Wait up to 2 seconds for impact
      myAcc.getGValues(&g);
      float magnitude = sqrt(g.x*g.x + g.y*g.y + g.z*g.z);

      if (magnitude > 5.0) { // Adjust threshold based on your test
        Serial.print("Impact Detected! G-force = ");
        Serial.println(magnitude);
        impactDetected = true;
        break;
      }
    }

    freeFallDetected = false;
    myAcc.readAndClearInterrupts();
  }
}

void freeFallISR() {
  freeFallDetected = true;
}
