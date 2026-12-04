#include <Servo.h>

constexpr uint8_t POWER_BUTTON_PIN = 2;
constexpr uint8_t SCAN_BUTTON_PIN = 4;
constexpr uint8_t SERVO_PIN = 6;
constexpr uint8_t SCAN_LED_PIN = 7;
constexpr uint8_t TRIG_PIN = 9;
constexpr uint8_t ECHO_PIN = 10;

// Leave room at both ends for the real servo, probe housing and cable.
constexpr int FIRST_ANGLE = 10;
constexpr int LAST_ANGLE = 170;
constexpr int HOME_ANGLE = 90;
constexpr int ANGLE_STEP = 5;
constexpr unsigned long DEBOUNCE_MS = 25;
constexpr unsigned long STARTUP_SETTLE_MS = 400;
constexpr unsigned long STEP_SETTLE_MS = 80;
constexpr unsigned long ECHO_TIMEOUT_US = 26000;  // Allows the sensor's full range.
constexpr unsigned long ECHO_US_PER_CM = 58;
constexpr unsigned long DISPLAY_MIN_TENTHS_CM = 20;
constexpr unsigned long DISPLAY_MAX_TENTHS_CM = 2000;

class Button {
 public:
  explicit Button(uint8_t pin) : pin_(pin) {}

  void begin(unsigned long now) {
    pinMode(pin_, INPUT_PULLUP);
    stable_ = raw_ = digitalRead(pin_);
    changedAt_ = now;
  }

  bool pressed(unsigned long now) {
    const uint8_t level = digitalRead(pin_);
    if (level != raw_) {
      raw_ = level;
      changedAt_ = now;
    }
    if (stable_ == raw_ || now - changedAt_ < DEBOUNCE_MS) {
      return false;
    }
    stable_ = raw_;
    return stable_ == LOW;
  }

 private:
  const uint8_t pin_;
  uint8_t raw_ = HIGH;
  uint8_t stable_ = HIGH;
  unsigned long changedAt_ = 0;
};

enum class Mode { Standby, Ready, Scanning, Paused };

Servo scanner;
Button powerButton(POWER_BUTTON_PIN);
Button scanButton(SCAN_BUTTON_PIN);
Mode mode = Mode::Standby;
int angle = HOME_ANGLE;
int direction = ANGLE_STEP;
unsigned long lastMoveMs = 0;
unsigned long waitForMoveMs = STARTUP_SETTLE_MS;

unsigned long measureEcho() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  return pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);
}

void reportReading(unsigned long echoUs) {
  Serial.print(angle);
  Serial.print(',');

  if (echoUs == 0) {
    Serial.println(F(",no_echo"));
    return;
  }

  // Convert and round once so the status matches the reported distance.
  const unsigned long distanceTenthsCm = (echoUs * 10 + ECHO_US_PER_CM / 2) / ECHO_US_PER_CM;
  Serial.print(distanceTenthsCm / 10);
  Serial.print('.');
  Serial.print(distanceTenthsCm % 10);
  Serial.print(',');
  if (distanceTenthsCm < DISPLAY_MIN_TENTHS_CM || distanceTenthsCm > DISPLAY_MAX_TENTHS_CM) {
    Serial.println(F("out_of_range"));
  } else {
    Serial.println(F("ok"));
  }
}

void beginScan(unsigned long now) {
  if (mode == Mode::Ready) {
    angle = FIRST_ANGLE;
    direction = ANGLE_STEP;
    scanner.write(angle);
    waitForMoveMs = STARTUP_SETTLE_MS;
  } else {
    // A paused servo holds its last target. Give it a fresh settling interval.
    waitForMoveMs = STEP_SETTLE_MS;
  }
  lastMoveMs = now;
  mode = Mode::Scanning;
  digitalWrite(SCAN_LED_PIN, HIGH);
  Serial.println(F("# SCANNING"));
}

void setup() {
  Serial.begin(115200);
  Serial.println(F("angle_deg,distance_cm,status"));
  Serial.println(F("# STANDBY"));
  pinMode(TRIG_PIN, OUTPUT);
  digitalWrite(TRIG_PIN, LOW);
  pinMode(ECHO_PIN, INPUT);
  pinMode(SCAN_LED_PIN, OUTPUT);
  digitalWrite(SCAN_LED_PIN, LOW);
  const unsigned long now = millis();
  powerButton.begin(now);
  scanButton.begin(now);
  scanner.attach(SERVO_PIN);
  scanner.write(HOME_ANGLE);
}

void loop() {
  const unsigned long now = millis();
  const bool togglePower = powerButton.pressed(now);
  const bool toggleScan = scanButton.pressed(now);

  if (togglePower) {
    if (mode == Mode::Standby) {
      mode = Mode::Ready;
      Serial.println(F("# READY"));
    } else {
      mode = Mode::Standby;
      digitalWrite(SCAN_LED_PIN, LOW);
      scanner.write(HOME_ANGLE);
      Serial.println(F("# STANDBY"));
    }
  } else if (toggleScan && mode != Mode::Standby) {
    if (mode == Mode::Scanning) {
      mode = Mode::Paused;
      digitalWrite(SCAN_LED_PIN, LOW);
      Serial.println(F("# PAUSED"));
    } else {
      beginScan(now);
    }
  }

  if (mode != Mode::Scanning || now - lastMoveMs < waitForMoveMs) {
    return;
  }

  reportReading(measureEcho());
  if (angle == LAST_ANGLE || (angle == FIRST_ANGLE && direction < 0)) {
    direction = -direction;
  }
  angle += direction;
  scanner.write(angle);
  lastMoveMs = millis();
  waitForMoveMs = STEP_SETTLE_MS;
}
