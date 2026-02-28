#define Arming_pin 0
#define Release_pin 2
#define Payload_drop 3
#define trigger_pin 1

void setup() {
  pinMode(Arming_pin, INPUT);
  pinMode(Release_pin, INPUT);
  pinMode(Payload_drop, INPUT);
  pinMode(trigger_pin, OUTPUT);
}

void loop() {
  // Read the pin states
  int armingState = digitalRead(Arming_pin);
  int releaseState = digitalRead(Release_pin);
  int payloadState = digitalRead(Payload_drop);

  if ((armingState == HIGH) && (releaseState == HIGH) && (payloadState == LOW)) { 
    //digitalWrite(trigger_pin, LOW);
    delay(3000); // Change to 5000 for 5 sec, 10000 for 10 sec
    digitalWrite(trigger_pin, HIGH);
    delay(1000000000000);
  } else {
    digitalWrite(trigger_pin, LOW); // Ensure the trigger resets when conditions are not met
  }
}
