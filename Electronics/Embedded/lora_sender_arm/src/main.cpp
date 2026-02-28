#include <SPI.h>
#include <LoRa.h>

#define SS 15   // LoRa NSS
#define RST 16  // LoRa RESET
#define DIO0 2  // LoRa DIO0

#define ARM_BUTTON D2
#define ARM_LED D4

void setup() {
    Serial.begin(9600);
    pinMode(ARM_BUTTON, INPUT_PULLUP);
    pinMode(ARM_LED, OUTPUT);

    SPI.begin();
    LoRa.setPins(SS, RST, DIO0);

    if (!LoRa.begin(433E6)) {
        Serial.println("LoRa Initialization Failed!");
        while (1);
    }
    Serial.println("LoRa Sender Ready!");
      digitalWrite(ARM_LED, LOW); // Ensure LED is OFF at startup
}

void loop() {
    if (digitalRead(ARM_BUTTON) == LOW) {
        Serial.println("Sending: ARM");
        LoRa.beginPacket();
        LoRa.print("ARM");
        LoRa.endPacket();
        digitalWrite(ARM_LED, HIGH);  // Turn LED ON to show ARM sent
    }
    else{
      digitalWrite(ARM_LED, LOW); 
    }

    delay(100);  // Small delay to avoid bouncing
}
