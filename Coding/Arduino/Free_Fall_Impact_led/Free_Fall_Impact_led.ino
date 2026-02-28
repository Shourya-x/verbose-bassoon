#include <Wire.h>
#include <ADXL345_WE.h>
#include <Adafruit_NeoPixel.h>

#define ADXL345_I2CADDR 0x53
const int int2Pin = 2;   // ADXL345 INT2 pin

#define LED_PIN     5    // NeoPixel Data Pin
#define NUMPIXELS   1    // We only have 1 pixel
#define MOSFET      4    // Payload Detonation Pin
#define TIMER       3    // Timer Selector Pin
#define IMPACT      6    // Impact Selector Pin

bool codeDone = false ;

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

volatile bool freeFallDetected = false;
bool impactDetected = false;

ADXL345_WE myAcc = ADXL345_WE(ADXL345_I2CADDR);

void setup() {
  Wire.begin();
  Serial.begin(115200);

  pixels.begin();
  pixels.clear();
  pixels.show();
  pinMode(MOSFET, OUTPUT);
  pinMode(TIMER, INPUT_PULLUP);   
  pinMode(IMPACT, INPUT_PULLUP);  

  if(!myAcc.init()){
    Serial.println("ADXL345 not connected!");
    while(1);
  }

  myAcc.setDataRate(ADXL345_DATA_RATE_100);  // Faster sample for impact
  myAcc.setRange(ADXL345_RANGE_16G);         // Max range

  // Free fall: <0.4g for at least 100ms
  myAcc.setFreeFallThresholds(0.4, 100);// free fall time setting
  myAcc.setInterrupt(ADXL345_FREEFALL, INT_PIN_2);

  attachInterrupt(digitalPinToInterrupt(int2Pin), freeFallISR, RISING);
  myAcc.readAndClearInterrupts();

  Serial.println("System ready...");

  // Start with GREEN (safe)
  setPixelColor(0, 225, 0);  
}

void loop() {
        int currentTimer = digitalRead(3);
    int currentImpact = digitalRead(6);
    if (codeDone == false){

    Serial.print("TIMER pin (4): ");
    Serial.print(currentTimer);
    Serial.print(" | IMPACT pin (5): ");
    Serial.println(currentImpact);
    } 

  if (impactDetected) {
    // Already detected, hold RED forever
    setPixelColor(255, 0, 0);
    return;
  }

  xyzFloat g;
  myAcc.getGValues(&g);

  if (freeFallDetected) {
    // Impact mode: Timer HIGH, Impact LOW
    if((currentTimer == 1)&&(currentImpact == 1)){
        Serial.println("Mode: Impact Detection");
        Serial.println("Free Fall Detected! Waiting for impact...");

        unsigned long start = millis();
        while (millis() - start < 2000) { // wait up to 2 sec for impact
            myAcc.getGValues(&g);
            float magnitude = sqrt(g.x*g.x + g.y*g.y + g.z*g.z);

            if (magnitude > 5.0) {  // threshold for impact
                Serial.print("Impact Detected! G-force = ");
                Serial.println(magnitude);
                impactDetected = true;
                digitalWrite(MOSFET, HIGH);
                setPixelColor(255, 0, 0); // turn RED only on impact
                codeDone = true;
                break;
            }
        }
    }
    // Timer mode: Timer LOW, Impact HIGH  
    else if((currentTimer == 0)&&(currentImpact == 1)){
        Serial.println("Mode: Timer (10 sec)");
        for (int i = 0; i < 10; i++) {
            setPixelColor(0, 0, 255); // BLUE blink
            delay(500);
            setPixelColor(0, 0, 0);   // OFF
            delay(500);
        }
        digitalWrite(MOSFET, HIGH);
        impactDetected = true;
        codeDone = true;
        setPixelColor(255, 0, 0); // turn RED after detonation
    }
    
    freeFallDetected = false;
    myAcc.readAndClearInterrupts();
}
}

void freeFallISR() {
  freeFallDetected = true;
}

void setPixelColor(uint8_t r, uint8_t g, uint8_t b) {
  pixels.setPixelColor(0, pixels.Color(r, g, b));
  pixels.show();
}
