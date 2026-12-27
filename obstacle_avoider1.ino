const int TRIG_PIN = 7;
const int ECHO_PIN = 6;
const int LED_PIN  = 12;

// L293D direction control pins
const int IN1 = 8;   // Left motor direction A
const int IN2 = 9;   // Left motor direction B
const int IN3 = 10;  // Right motor direction A
const int IN4 = 11;  // Right motor direction B

const float OBSTACLE_CM = 20.0;
const unsigned long ECHO_TIMEOUT_US = 30000;

long readUltrasonicPulse(int triggerPin, int echoPin) {
  pinMode(triggerPin, OUTPUT);
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);

  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);

  pinMode(echoPin, INPUT);
  return pulseIn(echoPin, HIGH, ECHO_TIMEOUT_US);
}

float pulseToCm(long pulseUs) {
  if (pulseUs <= 0) {
    return -1.0; // Timeout or no echo
  }
  return 0.01723 * pulseUs;
}

void setLedState(bool blocked) {
  uint8_t state = blocked ? HIGH : LOW;
  digitalWrite(LED_PIN, state);
  digitalWrite(LED_BUILTIN, state);
}

void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnAvoid() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(LED_PIN, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);

  stopMotors();
  setLedState(false);

  Serial.begin(9600);
}

void loop() {
  long pulseUs = readUltrasonicPulse(TRIG_PIN, ECHO_PIN);
  float distanceCm = pulseToCm(pulseUs);
  bool blocked = (distanceCm > 0) && (distanceCm < OBSTACLE_CM);

  if (blocked) {
    setLedState(true);
    turnAvoid();
  } else {
    setLedState(false);
    moveForward();
  }

  Serial.print("Pulse (us): ");
  Serial.print(pulseUs);
  Serial.print(" | Distance (cm): ");
  Serial.print(distanceCm);
  Serial.print(" | Blocked: ");
  Serial.println(blocked ? "YES" : "NO");

  delay(50);
}
