#define Arming_pin 0
#define Release_pin 2
#define Payload_drop 3
#define trigger_pin 1

void setup() {
  pinMode(Arming_pin, INPUT_PULLUP);  // Enable internal pull-ups
  pinMode(Release_pin, INPUT_PULLUP); // Enable internal pull-ups
  pinMode(Payload_drop, INPUT_PULLUP); // Enable internal pull-ups
  pinMode(trigger_pin, OUTPUT);

  digitalWrite(trigger_pin, LOW); // Ensure trigger is off at startup
}

void loop() {
  // Read the pin states (LOW means button pressed due to pull-ups)
  int armingState = digitalRead(Arming_pin);
  int releaseState = digitalRead(Release_pin);
  int payloadState = digitalRead(Payload_drop);

  // Adjust logic to match pull-up setup: LOW = pressed, HIGH = not pressed
   if ((armingState == LOW) && (releaseState == LOW) && (payloadState == LOW)) {
 digitalWrite(trigger_pin, LOW); // Reset trigger if conditions are not met
  }
  if ((armingState == LOW) && (releaseState == LOW) && (payloadState == HIGH)) {
    delay(3000); // Delay before triggering
    digitalWrite(trigger_pin, HIGH); // Fire the trigger
    while (1); // Stop execution after detonation
  } else {
    digitalWrite(trigger_pin, LOW); // Reset trigger if conditions are not met
  }
}
