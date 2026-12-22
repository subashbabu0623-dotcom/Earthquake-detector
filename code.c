/*
  EARTHQUAKE DETECTOR - Arduino Nano + SW-420 + 3 LEDs + Active Buzzer

  GREEN  = stable (no vibration)
  YELLOW = mild vibration
  RED    = hard vibration (buzzer beeps continuously)

  WIRING
  SW-420 : VCC -> 5V, GND -> GND, DO -> D2
  Green LED  : D5 -> 220 ohm -> LED long leg (+), short leg (-) -> GND
  Yellow LED : D6 -> 220 ohm -> LED long leg (+), short leg (-) -> GND
  Red LED    : D7 -> 220 ohm -> LED long leg (+), short leg (-) -> GND
  Buzzer     : + (long leg / marked side) -> D8, - -> GND
*/

// ---------- PINS ----------
const byte SENSOR_PIN = 2;
const byte GREEN_LED  = 5;
const byte YELLOW_LED = 6;
const byte RED_LED    = 7;
const byte BUZZER_PIN = 8;

// ---------- TUNING (change these to adjust sensitivity) ----------
const unsigned long WINDOW_MS   = 500;   // how long we count vibration pulses
const byte          MILD_PULSES = 2;     // pulses in one window -> YELLOW
const byte          HARD_PULSES = 8;     // pulses in one window -> RED
const unsigned long DEBOUNCE_MS = 5;     // ignore pulses closer than this
const unsigned long HOLD_MS     = 2500;  // keep alert visible this long after shaking stops
const unsigned long BEEP_MS     = 150;   // red alarm beep speed

// ---------- VARIABLES ----------
bool idleState = LOW;          // sensor output when NOT vibrating (auto-detected)
bool lastActive = false;
unsigned long lastPulseTime = 0;
unsigned long windowStart = 0;
unsigned long levelTimer = 0;
unsigned long buzzUntil = 0;
int pulseCount = 0;
byte level = 0;                // 0 = green, 1 = yellow, 2 = red

void setup() {
  Serial.begin(9600);
  pinMode(SENSOR_PIN, INPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Startup self-test: all LEDs on + one beep
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(YELLOW_LED, HIGH);
  digitalWrite(RED_LED, HIGH);
  digitalWrite(BUZZER_PIN, HIGH);
  delay(300);
  digitalWrite(BUZZER_PIN, LOW);
  delay(700);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);

  // Calibration: keep the device still for 2 seconds.
  // This detects whether your SW-420 module idles HIGH or LOW.
  Serial.println("Calibrating... keep device still");
  int highCount = 0;
  for (int i = 0; i < 400; i++) {
    if (digitalRead(SENSOR_PIN) == HIGH) highCount++;
    delay(5);
  }
  idleState = (highCount > 200) ? HIGH : LOW;
  Serial.print("Idle state = ");
  Serial.println(idleState == HIGH ? "HIGH" : "LOW");
  Serial.println("Detector ready.");

  windowStart = millis();
  setLeds(0);
}

void loop() {
  unsigned long now = millis();

  // ----- 1. Read sensor and count vibration pulses -----
  bool active = (digitalRead(SENSOR_PIN) != idleState);
  if (active && !lastActive && (now - lastPulseTime >= DEBOUNCE_MS)) {
    pulseCount++;
    lastPulseTime = now;
  }
  lastActive = active;

  // ----- 2. At the end of each window, decide the alert level -----
  if (now - windowStart >= WINDOW_MS) {
    byte newLevel = 0;
    if (pulseCount >= HARD_PULSES)      newLevel = 2;
    else if (pulseCount >= MILD_PULSES) newLevel = 1;

    if (newLevel > level) {                       // got stronger -> react instantly
      level = newLevel;
      levelTimer = now;
      if (level == 1) buzzUntil = now + 200;      // one short beep for mild
      setLeds(level);
      printLevel(pulseCount);
    } else if (newLevel == level && level > 0) {  // still shaking -> refresh timer
      levelTimer = now;
    } else if (newLevel < level && (now - levelTimer >= HOLD_MS)) {
      level = newLevel;                           // calm down after hold time
      levelTimer = now;
      setLeds(level);
      printLevel(pulseCount);
    }

    pulseCount = 0;
    windowStart = now;
  }

  // ----- 3. Buzzer control (non-blocking) -----
  if (level == 2) {
    digitalWrite(BUZZER_PIN, ((now / BEEP_MS) % 2 == 0) ? HIGH : LOW);
  } else {
    digitalWrite(BUZZER_PIN, (now < buzzUntil) ? HIGH : LOW);
  }
}

void setLeds(byte lvl) {
  digitalWrite(GREEN_LED,  lvl == 0 ? HIGH : LOW);
  digitalWrite(YELLOW_LED, lvl == 1 ? HIGH : LOW);
  digitalWrite(RED_LED,    lvl == 2 ? HIGH : LOW);
}

void printLevel(int pulses) {
  Serial.print("Pulses: ");
  Serial.print(pulses);
  Serial.print("  ->  ");
  if (level == 0)      Serial.println("GREEN (stable)");
  else if (level == 1) Serial.println("YELLOW (mild vibration)");
  else                 Serial.println("RED (HARD VIBRATION!)");
}
