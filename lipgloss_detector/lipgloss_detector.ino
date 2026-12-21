// Lipgloss tube detector - "Waiting pulse" light effect
// HC-SR04: Trig -> D9, Echo -> D10
// Buzzer + -> D8, LED (via 220 ohm resistor) -> D6 (PWM pin, so it can fade)
//
// No tube:   LED breathes slowly, as if saying "put your lipgloss here"
// Tube in:   LED smoothly brightens to a steady glow and stays on, chime plays
// Tube out:  LED goes back to breathing

const int TRIG_PIN   = 9;
const int ECHO_PIN   = 10;
const int BUZZER_PIN = 8;
const int LED_PIN    = 6;

const float MIN_CM = 2.0;   // closer than this = unreliable reading
const float MAX_CM = 12.0;  // tube counts as "present" inside this distance

// How many missed readings in a row before we decide the tube is gone.
// Stops the light dropping back to breathing if the sensor misses one echo.
const int MISSES_TO_REMOVE = 3;

// ---- LIGHT SETTINGS ----
const unsigned long PULSE_PERIOD_MS = 2500; // one full breath (in + out). Bigger = slower
const int PULSE_MIN = 5;      // dimmest point of the breath (0-255)
const int PULSE_MAX = 140;    // brightest point of the breath (0-255)
const int ON_BRIGHTNESS = 255; // steady brightness while the tube is in
const int FADE_UP_MS = 300;    // how long the "welcome" fade-up takes

// ---- PICK YOUR SOUND HERE ----
// 0 = no sound
// 1 = ascending chime (original)
// 2 = doorbell "ding-dong"
// 3 = two quick happy beeps
// 4 = sparkle (fast high notes)
// 5 = siren sweep
const int SOUND = 1;

const unsigned long SENSOR_INTERVAL_MS = 100; // how often to check for the tube

// ---- DEBUG ----
// true  = print every distance reading in the Serial Monitor (for setting MIN_CM / MAX_CM)
// false = only print when the tube arrives or leaves
const bool DEBUG = true;

bool tubePresent = false;
int missCount = 0;
int ledLevel = 0;                    // current LED brightness (0-255)
unsigned long pulseStart = 0;        // when the current breathing cycle started
unsigned long lastSensorCheck = 0;

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  analogWrite(LED_PIN, 0);
  Serial.begin(9600);
  Serial.println("Lipgloss detector ready. Hold a tube 5-10 cm from the sensor.");
  pulseStart = millis();
}

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // time out after 30 ms
  if (duration == 0) return -1;                    // no echo
  return duration * 0.0343 / 2.0;                  // speed of sound, there and back
}

void setLed(int level) {
  ledLevel = constrain(level, 0, 255);
  analogWrite(LED_PIN, ledLevel);
}

// Breathing brightness for the "waiting" state.
// Starts at the top of a breath, so it eases down smoothly after a tube is removed.
int pulseLevel() {
  unsigned long t = (millis() - pulseStart) % PULSE_PERIOD_MS;
  float phase = (float)t / PULSE_PERIOD_MS;            // 0.0 -> 1.0
  float wave = 0.5 + 0.5 * cos(phase * 2.0 * PI);      // 1 -> 0 -> 1
  wave = wave * wave;                                  // feels smoother to the eye
  return PULSE_MIN + (int)((PULSE_MAX - PULSE_MIN) * wave);
}

// Smoothly brighten from the current level up to full.
void fadeUpToOn() {
  int start = ledLevel;
  int steps = 30;
  for (int i = 1; i <= steps; i++) {
    setLed(start + (ON_BRIGHTNESS - start) * i / steps);
    delay(FADE_UP_MS / steps);
  }
}

// Plays a list of notes. Each note: frequency in Hz (0 = silence) and length in ms.
void playNotes(const int notes[], const int lengths[], int count) {
  for (int i = 0; i < count; i++) {
    if (notes[i] > 0) tone(BUZZER_PIN, notes[i], lengths[i]);
    delay(lengths[i] + 30);   // small gap so notes don't blur together
  }
  noTone(BUZZER_PIN);
}

void playSound() {
  if (SOUND == 1) {          // ascending chime: C E G C
    int n[] = {523, 659, 784, 1047};
    int l[] = {150, 150, 150, 250};
    playNotes(n, l, 4);
  } else if (SOUND == 2) {   // doorbell: high then low
    int n[] = {988, 784};
    int l[] = {350, 500};
    playNotes(n, l, 2);
  } else if (SOUND == 3) {   // two quick happy beeps
    int n[] = {1319, 0, 1319};
    int l[] = {80, 60, 80};
    playNotes(n, l, 3);
  } else if (SOUND == 4) {   // sparkle
    int n[] = {1568, 2093, 2637, 2093, 3136};
    int l[] = {60, 60, 60, 60, 150};
    playNotes(n, l, 5);
  } else if (SOUND == 5) {   // siren sweep up and down
    for (int f = 600; f <= 1600; f += 20) { tone(BUZZER_PIN, f); delay(4); }
    for (int f = 1600; f >= 600; f -= 20) { tone(BUZZER_PIN, f); delay(4); }
    noTone(BUZZER_PIN);
  }
  // SOUND == 0: stay silent
}

void checkSensor() {
  float cm = readDistanceCm();
  bool inRange = (cm >= MIN_CM && cm <= MAX_CM);

  if (DEBUG) {
    Serial.print("Distance: ");
    if (cm < 0) Serial.print("no echo");
    else { Serial.print(cm, 1); Serial.print(" cm"); }
    Serial.println(inRange ? "   -> counts as TUBE" : "   -> counts as EMPTY");
  }

  if (inRange) {
    missCount = 0;
    if (!tubePresent) {
      // Tube just arrived
      tubePresent = true;
      Serial.print("Tube detected at cm: ");
      Serial.println(cm, 1);
      fadeUpToOn();     // breathing -> smooth fade up -> steady glow
      playSound();
    }
  } else if (tubePresent) {
    missCount++;
    if (missCount >= MISSES_TO_REMOVE) {
      // Tube has really gone: go back to breathing
      tubePresent = false;
      missCount = 0;
      pulseStart = millis();
      Serial.println("Tube removed.");
    }
  }
}

void loop() {
  // Check the sensor every SENSOR_INTERVAL_MS, without pausing the light animation
  if (millis() - lastSensorCheck >= SENSOR_INTERVAL_MS) {
    lastSensorCheck = millis();
    checkSensor();
  }

  // Update the light every pass through the loop
  if (tubePresent) {
    setLed(ON_BRIGHTNESS);
  } else {
    setLed(pulseLevel());
  }

  delay(10);
}
