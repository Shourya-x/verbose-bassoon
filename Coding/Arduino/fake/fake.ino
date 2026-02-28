// ================= FAKE FLIGHT SYSTEM (ZERO-BASE) =================
// Board: Arduino Nano
// All primary values start at ZERO
// GPS only jitters by ±1 in last decimal

// ---------------- DATA ----------------
float altitude = 0.0;
float verticalSpeed = 0.0;
int accMag = 0;

// Fixed GPS base (can be anything)
float latitude  = 29.390000;
float longitude = 79.450000;200

// ---------------- STATES ----------------
enum State { SAFE, ARMED, FREEFALL, DEPLOYED };
State systemState = SAFE;

unsigned long lastUpdate = 0;
unsigned long stateTimer = 0;

void setup() {
  Serial.begin(115200);
  randomSeed(analogRead(A0));

  Serial.println("FAKE ZERO-BASE SYSTEM READY");
  stateTimer = millis();
}

void loop() {
  unsigned long now = millis();

  if (now - lastUpdate >= 200) {   // 5 Hz
    lastUpdate = now;

    updateStateMachine();
    updateFakeData();
    sendPacket();
  }
}

// ================= STATE MACHINE =================
void updateStateMachine() {
  unsigned long t = millis() - stateTimer;

  if (t < 3000) systemState = SAFE;
  else if (t < 6000) systemState = ARMED;
  else if (t < 12000) systemState = FREEFALL;
  else if (t < 15000) systemState = DEPLOYED;
  else {
    stateTimer = millis(); // restart
    systemState = SAFE;
  }
}

// ================= FAKE DATA =================
void updateFakeData() {
  // Everything stays zero
  altitude = 0.0;
  verticalSpeed = 0.0;
  accMag = 0;

  // GPS micro-jitter ±1 in last decimal
  latitude  += random(-1, 2) * 0.000001;
  longitude += random(-1, 2) * 0.000001;
}

// ================= OUTPUT =================
void sendPacket() {

  Serial.print("STATE:");
  printState();

  Serial.print(",ALT:");
  Serial.print(altitude, 2);

  Serial.print(",VSPD:");
  Serial.print(verticalSpeed, 2);

  Serial.print(",ACC:");
  Serial.print(accMag);

  Serial.print(",LAT:");
  Serial.print(latitude, 6);

  Serial.print(",LON:");
  Serial.println(longitude, 6);
}

void printState() {
  if (systemState == SAFE) Serial.print("SAFE");
  else if (systemState == ARMED) Serial.print("ARMED");
  else if (systemState == FREEFALL) Serial.print("FREEFALL");
  else if (systemState == DEPLOYED) Serial.print("DEPLOYED");
}
