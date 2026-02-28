// this code works 

// this is production code now

/* 


Led color  | Mode 
 green     | Safe / ideal
 Blue      | Armed 
 Red       | Brust mode / do not not even close 


 */



#include <Adafruit_NeoPixel.h>

#define Arming_pin D0      // the arming pin
#define Release_pin D1     // the conformation wire for the drop
#define Payload_drop D2    // the physical drop clip pin
#define trigger_pin D3     // the pin for the output of the detonator
#define SAFE_LED_PIN  D6        // the output for led
#define ARM_LED_PIN  D7        // the output for led
#define BLAST_LED_PIN  D5        // the output for led

const int bust_time = 5 ;

bool armed = false ;



void setup() {

  Serial.begin(9600);
  pinMode(Arming_pin, INPUT_PULLUP);
  pinMode(Release_pin, INPUT_PULLUP); 
  pinMode(Payload_drop, INPUT_PULLUP);
  pinMode(trigger_pin, OUTPUT);
  pinMode(SAFE_LED_PIN, OUTPUT);
  pinMode(ARM_LED_PIN, OUTPUT);
  pinMode(BLAST_LED_PIN, OUTPUT);
  Serial.println("Serial start");
  digitalWrite(trigger_pin, HIGH); // Ensure it starts LOW
  digitalWrite(SAFE_LED_PIN, HIGH); 
  armed = false ;
}

void loop() {
  // Read the pin states (LOW means pressed due to PULLUP)
  int armingState = digitalRead(Arming_pin);
  int releaseState = digitalRead(Release_pin);
  int payloadState = digitalRead(Payload_drop);
    digitalWrite(SAFE_LED_PIN, HIGH); 



   if(armingState == HIGH ){
    armed = true ;
     Serial.println("Armed bomb"); 

    digitalWrite(ARM_LED_PIN, HIGH); 
        digitalWrite(SAFE_LED_PIN, LOW); 
   } 
   if (armed == true){
      if ((releaseState == HIGH) && (payloadState == LOW)){
        
           digitalWrite(BLAST_LED_PIN, HIGH); 
           digitalWrite(ARM_LED_PIN, LOW); 
           digitalWrite(SAFE_LED_PIN, LOW); 
           delay(bust_time * 1000);
           Serial.println("Booooooooommmmmmmm!!!!!!!!!");
           digitalWrite(trigger_pin, LOW);
           //armed = false ;
      }
   }
    else {
    digitalWrite(trigger_pin, HIGH);
    
    digitalWrite(SAFE_LED_PIN, HIGH); 
     // Set the LED to pure green:
     // strip.setPixelColor(LED_COUNT, 0, 255, 0);
    Serial.println(" noo   Booooooooommmmmmmm!!!!!!!!!");
  }


}


