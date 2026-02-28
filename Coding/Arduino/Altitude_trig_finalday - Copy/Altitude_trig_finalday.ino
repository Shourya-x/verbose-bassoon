#include <Wire.h>
#include <MS5611.h>

#define Safe_led 2
#define Blast_led 3
#define Armed_led 4
#define trigger_pin 5
#define Clip_in 6
#define Arm_in 7
#define Release_in 8

const int Desired_height = 1 ;

MS5611 ms5611;
float groundAltitude = 0;  // Stores initial ground level altitude
float baseAltitude = 0;    // Stores altitude at payload release
const float ALTITUDE_CHANGE_THRESHOLD = 1;  // Ignore changes smaller than 0.5m
float previousAltitude = 0;

bool armed = false;
bool altisave = false;
bool startprocedure = false;

void setup() {
    Serial.begin(115200);
    Serial.println("Serial Begin");
     Wire.begin();

    // Check sensor
    if (!ms5611.begin()) {
        Serial.println("MS5611 sensor not found!");
        while (1);
    }

    // Define pin modes
    pinMode(Safe_led, OUTPUT);
    pinMode(Blast_led, OUTPUT);
    pinMode(Armed_led, OUTPUT);
    pinMode(trigger_pin, OUTPUT);
    pinMode(Clip_in, INPUT_PULLUP);
    pinMode(Arm_in, INPUT_PULLUP);
    pinMode(Release_in, INPUT_PULLUP);

    // Default states
    digitalWrite(trigger_pin, LOW);
    digitalWrite(Safe_led, HIGH);w

    // Calibrate ground altitude
    delay(1000);
    ms5611.read();
    groundAltitude = getAltitude(ms5611.getPressure());
    Serial.print("\t");
    Serial.print(groundAltitude);
    Serial.println("Ground Altitude Locked: " + String(groundAltitude));
}

// Function to calculate altitude from pressure
float getAltitude(float pressure) {
    const float seaLevelPressure = 1013.25;
    return 44330.0 * (1.0 - pow(pressure / seaLevelPressure, 0.1903));
}

void loop() {
    digitalWrite(Safe_led, HIGH);
    ms5611.read();
    float pressure = ms5611.getPressure();
    float currentAltitude = getAltitude(pressure);

    // Calculate altitude
    float absoluteAltitude = currentAltitude;
    float altitudeAboveGround = absoluteAltitude - groundAltitude;

    if (abs(altitudeAboveGround - previousAltitude) >= ALTITUDE_CHANGE_THRESHOLD) {
        previousAltitude = altitudeAboveGround;


    // Serial Plotter Data
    Serial.print("\t");
    Serial.print(groundAltitude);
    Serial.print("\t");
    Serial.print(absoluteAltitude);
    Serial.print("\t");
    Serial.print(absoluteAltitude - baseAltitude);
    Serial.print("\t");
    Serial.print(baseAltitude);
    Serial.print("\t");
    Serial.println(altitudeAboveGround);

    // ** FIXED: Read Pin Values Correctly **
    if ((digitalRead(Arm_in) == HIGH) && (altisave == false)) {
        armed = true;
        baseAltitude = absoluteAltitude;
        altisave = true;
    }
    
    if(armed == true){ 
        Serial.println("Armed bomb");
        digitalWrite(Armed_led, HIGH);
        digitalWrite(Safe_led, LOW);
    }

    if ((armed == true) && (digitalRead(Release_in) == HIGH) && (digitalRead(Clip_in) == LOW)) {
        startprocedure = true;
        Serial.println("⚠️ Payload Released! Base Altitude Locked.");
    }

    if (startprocedure == true) {
        float relativeAltitude = absoluteAltitude - baseAltitude;
        float bustingAltitude = ((groundAltitude - baseAltitude) + Desired_height);

        if (relativeAltitude <= bustingAltitude) { 
            delay(3000);
            digitalWrite(trigger_pin, HIGH);
            Serial.println("🚀 Trigger Activated!");
            delay(1000);
            Serial.print("\t");
            Serial.println(relativeAltitude);
            Serial.print("\t");
            Serial.print(absoluteAltitude);
            Serial.print("\t");
            Serial.println(bustingAltitude);
            digitalWrite(trigger_pin, HIGH);
            digitalWrite(Blast_led , HIGH);
            while (1); // Stop execution
        }
    } else {
        digitalWrite(trigger_pin, LOW);
        digitalWrite(Safe_led, HIGH);
        Serial.println("No explosion triggered.");
    }

    delay(10);
 }
}
