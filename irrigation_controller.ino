/*
 * ============================================================
 *  Automated Irrigation Controller — Actuator Logic
 *  Project 2: Closed-Loop Feedback System
 * ============================================================
 *  Hardware:
 *    - Arduino Uno
 *    - Soil Moisture Sensor (analog, A0)
 *    - 5V Relay Module        (digital, D7)
 *    - Green LED  (pump ON)   (digital, D8)
 *    - Red LED    (pump OFF)  (digital, D9)
 *    - LCD 16x2 (I2C, addr 0x27) — optional display
 *
 *  Key Concepts:
 *    - Analog-to-Digital Conversion (ADC)  0–1023
 *    - Threshold logic gate (closed-loop)
 *    - Relay actuator switching
 * ============================================================
 */

// ── Pin Definitions ──────────────────────────────────────────
const int MOISTURE_PIN   = A0;   // Soil moisture sensor (analog)
const int RELAY_PIN      = 7;    // 5V relay module (active-LOW)
const int LED_PUMP_ON    = 8;    // Green LED  → pump running
const int LED_PUMP_OFF   = 9;    // Red LED    → pump idle

// ── Threshold (ADC units: 0 = very wet, 1023 = very dry) ────
//    Adjust this value to match your sensor & soil type
const int DRY_THRESHOLD  = 500;  // If reading > 500 → soil is too dry

// ── Timing ───────────────────────────────────────────────────
const unsigned long READ_INTERVAL = 2000;  // Read every 2 seconds
unsigned long lastReadTime = 0;

// ── State ────────────────────────────────────────────────────
bool pumpRunning = false;

// ─────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  Serial.println(F("=== Automated Irrigation Controller ==="));
  Serial.println(F("Initializing..."));

  pinMode(RELAY_PIN,    OUTPUT);
  pinMode(LED_PUMP_ON,  OUTPUT);
  pinMode(LED_PUMP_OFF, OUTPUT);

  // Safe initial state — pump OFF
  pumpOff();

  Serial.print(F("Dry threshold set to: "));
  Serial.println(DRY_THRESHOLD);
  Serial.println(F("System Ready. Monitoring soil moisture...\n"));
}

// ─────────────────────────────────────────────────────────────
void loop() {
  unsigned long now = millis();

  if (now - lastReadTime >= READ_INTERVAL) {
    lastReadTime = now;

    // ── Step 1: Read ADC (Analog-to-Digital Conversion) ──────
    int rawValue = analogRead(MOISTURE_PIN);

    // Convert to percentage (inverted: 0=dry → 100%, 1023=wet → 0%)
    int moisturePercent = map(rawValue, 1023, 0, 0, 100);
    moisturePercent = constrain(moisturePercent, 0, 100);

    // ── Step 2: Threshold Logic Gate ─────────────────────────
    bool soilTooDry = (rawValue > DRY_THRESHOLD);

    // ── Step 3: Actuator Control (Relay Switch) ───────────────
    if (soilTooDry && !pumpRunning) {
      pumpOn();
    } else if (!soilTooDry && pumpRunning) {
      pumpOff();
    }

    // ── Step 4: Serial Monitor Output ────────────────────────
    printStatus(rawValue, moisturePercent, soilTooDry);
  }
}

// ─────────────────────────────────────────────────────────────
//  Actuator Functions
// ─────────────────────────────────────────────────────────────

void pumpOn() {
  digitalWrite(RELAY_PIN,   LOW);   // Active-LOW relay → ON
  digitalWrite(LED_PUMP_ON,  HIGH);
  digitalWrite(LED_PUMP_OFF, LOW);
  pumpRunning = true;
  Serial.println(F(">>> RELAY TRIGGERED: Water Pump ACTIVATED <<<"));
}

void pumpOff() {
  digitalWrite(RELAY_PIN,   HIGH);  // Active-LOW relay → OFF
  digitalWrite(LED_PUMP_ON,  LOW);
  digitalWrite(LED_PUMP_OFF, HIGH);
  pumpRunning = false;
  Serial.println(F(">>> RELAY RELEASED:  Water Pump DEACTIVATED <<<"));
}

// ─────────────────────────────────────────────────────────────
//  Serial Status Display
// ─────────────────────────────────────────────────────────────

void printStatus(int raw, int percent, bool dry) {
  Serial.println(F("--------------------------------------------"));
  Serial.print(F("ADC Raw Value  : ")); Serial.println(raw);
  Serial.print(F("Moisture Level : ")); Serial.print(percent); Serial.println(F(" %"));
  Serial.print(F("Soil Status    : ")); Serial.println(dry ? F("TOO DRY  ⚠") : F("ADEQUATE ✓"));
  Serial.print(F("Pump State     : ")); Serial.println(pumpRunning ? F("ON  💧") : F("OFF"));
  Serial.println(F("--------------------------------------------\n"));
}
