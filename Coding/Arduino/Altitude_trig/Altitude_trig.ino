#include <Wire.h>
#include <MS5611.h>

MS5611 ms5611;
float baseAltitude = 0; // Reference altitude at startup
float basePressure = 1013.25; // Default sea level pressure, will update at startup

const int triggerPin = 7;
bool payloadDropped = false;

void setup() {
    Serial.begin(115200);
    pinMode(triggerPin, OUTPUT);
    digitalWrite(triggerPin, LOW);

    if (!ms5611.begin()) {
        Serial.println("MS5611 sensor not found!");
        while (1);
    }

    delay(1000); // Allow sensor to stabilize
    ms5611.read();
    basePressure = ms5611.getPressure(); // Capture pressure at startup
    baseAltitude = getAltitude(basePressure); // Set initial reference altitude
    Serial.print("Base Pressure: ");
    Serial.println(basePressure);
    Serial.print("Base Altitude: ");
    Serial.println(baseAltitude);
}

// Function to calculate altitude from pressure
float getAltitude(float pressure) {
    return 44330.0 * (1.0 - pow(pressure / basePressure, 0.1903)); // Use calibrated pressure
}

void loop() {
    ms5611.read();
    float pressure = ms5611.getPressure();

    // Apply a simple moving average (filter noise)
    static float smoothedAltitude = 0;
    float currentAltitude = getAltitude(pressure);
    smoothedAltitude = (smoothedAltitude * 0.8) + (currentAltitude * 0.2); 

    Serial.print("Altitude: ");
    Serial.println(smoothedAltitude);

    delay(100); // Slower sampling to reduce fluctuations
}
