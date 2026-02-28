// Add this diagnostic code
#include <Wire.h>  // Add this line!
void setup() {
  Serial.begin(115200);
  Serial.println("Starting power cycle test...");
  
  for(int i = 0; i < 5; i++) {
    Serial.print("Attempt ");
    Serial.print(i+1);
    Serial.print(": ");
    
    Wire.begin();
    delay(100);
    
    Wire.beginTransmission(0x53);
    byte error = Wire.endTransmission();
    
    if(error == 0) {
      Serial.println("ADXL345 detected!");
    } else {
      Serial.print("Error: ");
      Serial.println(error);
    }
    
    delay(1000);
  }
}
void loop(){}
