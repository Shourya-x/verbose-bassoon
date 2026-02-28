#define PWM_FREQ 20000
#define PWM_RES 8

#define M1_CH 0
#define M2_CH 1

#define M1_PWM 25
#define M1_DIR 26

#define M2_PWM 27
#define M2_DIR 14

void setup() {
  pinMode(M1_DIR, OUTPUT);
  pinMode(M2_DIR, OUTPUT);

  ledcSetup(M1_CH, PWM_FREQ, PWM_RES);
  ledcSetup(M2_CH, PWM_FREQ, PWM_RES);

  ledcAttachPin(M1_PWM, M1_CH);
  ledcAttachPin(M2_PWM, M2_CH);
}

void loop() {
  // ===== FORWARD =====
  digitalWrite(M1_DIR, HIGH);
  digitalWrite(M2_DIR, HIGH);

  ledcWrite(M1_CH, 150);
  ledcWrite(M2_CH, 150);
  delay(3000);

  // ===== STOP =====
  ledcWrite(M1_CH, 0);
  ledcWrite(M2_CH, 0);
  delay(2000);

  // ===== REVERSE =====
  digitalWrite(M1_DIR, LOW);
  digitalWrite(M2_DIR, LOW);

  ledcWrite(M1_CH, 150);
  ledcWrite(M2_CH, 150);
  delay(3000);

  // ===== STOP =====
  ledcWrite(M1_CH, 0);
  ledcWrite(M2_CH, 0);
  delay(3000);
}
