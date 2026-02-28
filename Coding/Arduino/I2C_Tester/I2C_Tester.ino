#include <Wire.h>

void setup() {
  Serial.begin(115200);  // Using Serial for Black Pill
  Wire.begin();
  delay(1000);
  Serial.println("Starting I2C scanner...");
  Serial.println("Scanning addresses 0x03 to 0x77...");
}

void loop() {
  byte devicesFound = 0;
  
  Serial.println("Scanning for I2C devices...");
  
  for (byte addr = 0x03; addr <= 0x77; addr++) {
    Wire.beginTransmission(addr);
    byte error = Wire.endTransmission();
    
    if (error == 0) {
      Serial.print("Found I2C device at address 0x");
      if (addr < 16) Serial.print("0");
      Serial.println(addr, HEX);
      devicesFound++;
    }
  }
  
  if (devicesFound == 0) {
    Serial.println("No I2C devices found");
  } else {
    Serial.print("Found ");
    Serial.print(devicesFound);
    Serial.println(" device(s)");
  }
  
  Serial.println("---");
  delay(5000); // Wait 5 seconds before next scan
}
