#include <Wire.h>
#include <MS5611.h>

MS5611 ms5611;
float groundAltitude = 0;  // Stores initial ground level altitude
float baseAltitude = 0;    // Stores altitude at payload release
const int triggerPin = 7;  // Pin for triggering the payload
bool payloadDropped = false;

void setup() {
    Serial.begin(115200);
    pinMode(triggerPin, OUTPUT);
    digitalWrite(triggerPin, LOW);
    
    if (!ms5611.begin()) {
        Serial.println("MS5611 sensor not found!");
        while (1);
    }

    // Initial calibration for ground level
    delay(1000);  // Allow sensor to stabilize
NEW SKETCH

    ms5611.read();
    groundAltitude = getAltitude(ms5611.getPressure());
    Serial.println("Ground Altitude Locked: " + String(groundAltitude));
}

// Function to calculate altitude from pressure
float getAltitude(float pressure) {
    const float seaLevelPressure = 1013.25;  // Standard atmospheric pressure in hPa
    return 44330.0 * (1.0 - pow(pressure / seaLevelPressure, 0.1903));
}

void loop() {
    ms5611.read(); // Read sensor data
    float pressure = ms5611.getPressure();
    float currentAltitude = getAltitude(pressure);

    // Calculate altitude relative to ground level
    float absoluteAltitude = currentAltitude;
    float altitudeAboveGround = absoluteAltitude - groundAltitude;

    // Plot data in Serial Plotter format
    Serial.print("\t");
   // Serial.print(" Absolute Altitude: ");
    Serial.print(absoluteAltitude);
    Serial.print("\t");
    //Serial.print(" Relative Altitude: ");
    Serial.print(absoluteAltitude - baseAltitude);
    Serial.print("\t");
    //Serial.print("altitudeAboveGround: ");
    Serial.println(altitudeAboveGround);

    if (!payloadDropped) {
        baseAltitude = absoluteAltitude;  // Update before release
    } 
    else {
        float relativeAltitude = absoluteAltitude - baseAltitude;

        if (relativeAltitude <= -10.0) { // Check if it has fallen 10m
            digitalWrite(triggerPin, HIGH);
            Serial.println("🚀 Trigger Activated!");
            delay(1000);
            digitalWrite(triggerPin, LOW);
            while (1); // Stop further execution
        }
    }

    // Simulated payload release detection (replace with actual detection)
    if (/* Condition to detect payload release */ false) {
        payloadDropped = true;
        Serial.println("⚠️ Payload Released! Base Altitude Locked.");
    }

    delay(10);
}
