#include <SPI.h>
#include <LoRa.h>

#define SS 15   // LoRa NSS
#define RST 16  // LoRa RESET
#define DIO0 2  // LoRa DIO0

#define ARM_LED D3
#define ARM_PIN D2

bool arm = false;


void setup() {
    Serial.begin(9600);
    pinMode(ARM_LED, OUTPUT);
    pinMode(ARM_PIN, OUTPUT);


    SPI.begin();
    LoRa.setPins(SS, RST, DIO0);

    if (!LoRa.begin(433E6)) {
        Serial.println("LoRa Initialization Failed!");
        while (1);
    }
    Serial.println("LoRa Receiver Ready!");
    digitalWrite(ARM_LED, LOW);
    digitalWrite(ARM_PIN, LOW);
}

void loop() {
    int packetSize = LoRa.parsePacket();
    if (packetSize) {
        String received = "";
        while (LoRa.available()) {
            received += (char)LoRa.read();
        }

        Serial.print("Received: ");
        Serial.println(received);

        if (received == "ARM") {
            arm = true;  // Toggle the state
            Serial.println("ARM ON");


        
        } 
        else {
          arm = false ;
        }


        }
    

    digitalWrite(ARM_LED, arm ? HIGH : LOW);
    digitalWrite(ARM_PIN, arm ? HIGH : LOW);

    delay(10);  // Small delay to prevent tight loops
}
