#include <SPI.h>
#include <LoRa.h>

#define SS 15   // LoRa NSS
#define RST 16  // LoRa RESET
#define DIO0 2  // LoRa DIO0

void setup() {
    Serial.begin(9600);
    delay(1000);  // Allow Serial to initialize

    Serial.println("Starting LoRa Receiver...");
    
    SPI.begin();  // ✅ Fixed SPI Initialization
    LoRa.setPins(SS, RST, DIO0);

    if (!LoRa.begin(433E6)) {
        Serial.println("LoRa Initialization Failed!");
        while (1) {
            delay(100);  // Prevent watchdog reset
        }
    }
    Serial.println("LoRa Initialized Successfully.");
}

void loop() {
    int packetSize = LoRa.parsePacket();
    if (packetSize) {
        Serial.print("Receiving Data: ");
        String data = "";

        while (LoRa.available()) {
            char c = (char)LoRa.read();
            data += c;

            // **Yield to prevent WDT reset**
            yield();  
        }
        Serial.println(data);
    }

    // **Add delay to prevent tight loops**
    delay(10);
}
