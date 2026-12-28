/*
========================================================
 PROJECT: SMOKE/GAS AND FLAME DETECTION SYSTEM
 BOARD  : Arduino Uno
 LCD    : RG1602A 16x2 with I2C
========================================================

PIN CONNECTIONS
--------------------------------------------------------
MQ Smoke/Gas Sensor:
  VCC  -> Arduino 5V
  GND  -> Arduino GND
  A0   -> Arduino A0
  D0   -> Arduino D2

Flame Sensor:
  VCC  -> Arduino 5V
  GND  -> Arduino GND
  DO   -> Arduino D3

I2C LCD (RG1602A):
  VCC  -> Arduino 5V
  GND  -> Arduino GND
  SDA  -> Arduino A4
  SCL  -> Arduino A5

Buzzer Module:
  Signal/+ -> Arduino D4
  GND/-    -> Arduino GND

LCD BEHAVIOUR:
  Row 1 : "Welcome" for first 5s, then "Monitoring.."
  Row 2 : Shows what is detected (scrolls if >16 chars)
           During 10s debounce after clear: keeps showing
           last alert. After 10s with no trigger: "All Clear"

BUZZER:
  Toggles ON/OFF every 500 ms during alarm (incl. debounce).

DEBOUNCE:
  Alarm stays ACTIVE for 10 seconds after sensors clear.
========================================================
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD I2C address; try 0x3F if 0x27 does not work
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Sensor pin definitions
const int MQ_ANALOG_PIN  = A0;
const int MQ_DIGITAL_PIN = 2;
const int FLAME_PIN      = 3;

// Buzzer output pin
const int BUZZER_PIN = 4;

// Analog threshold: calibrate for your sensor
const int SMOKE_THRESHOLD = 52;

// Active-LOW module outputs; change if your modules use HIGH
const int MQ_DETECTED_LEVEL    = LOW;
const int FLAME_DETECTED_LEVEL = LOW;

// Buzzer toggle interval
const unsigned long BUZZER_INTERVAL_MS = 500;

// Welcome screen duration (ms)
const unsigned long WELCOME_DURATION_MS = 5000UL;

// Debounce: alarm stays active 10s after sensors clear
const unsigned long ALARM_DEBOUNCE_MS = 10000UL;

// LCD scroll speed: one character every 400 ms
const unsigned long SCROLL_INTERVAL_MS = 400;

// ── State variables ───────────────────────────────────
unsigned long previousBuzzerMillis = 0;
bool          buzzerState          = false;

// Debounce tracking
bool          alarmActive          = false;
unsigned long alarmClearStartMs    = 0;
bool          alarmClearPending    = false;

// Stores the last DETECTED alert so debounce window shows it
String        lastAlertMsg         = "";

// LCD scroll state
String        scrollMsg            = "";
int           scrollPos            = 0;
unsigned long previousScrollMillis = 0;

// ── Helper: scrolling LCD row 2 ──────────────────────
// Messages <= 16 chars are shown statically.
// Messages > 16 chars scroll left one char every SCROLL_INTERVAL_MS.
void updateLcdRow2(const String &msg, unsigned long now)
{
  if (msg != scrollMsg)
  {
    scrollMsg = msg;
    scrollPos = 0;
    previousScrollMillis = now;

    lcd.setCursor(0, 1);
    String visible = scrollMsg.substring(0, 16);
    while (visible.length() < 16) visible += ' ';
    lcd.print(visible);
    return;
  }

  int msgLen = scrollMsg.length();

  if (msgLen <= 16)
  {
    lcd.setCursor(0, 1);
    String padded = scrollMsg;
    while (padded.length() < 16) padded += ' ';
    lcd.print(padded);
    return;
  }

  if (now - previousScrollMillis >= SCROLL_INTERVAL_MS)
  {
    previousScrollMillis = now;

    String visible = scrollMsg.substring(scrollPos, scrollPos + 16);
    while (visible.length() < 16) visible += ' ';
    lcd.setCursor(0, 1);
    lcd.print(visible);

    scrollPos++;
    if (scrollPos > msgLen - 16)
      scrollPos = 0;
  }
}

// ── setup ─────────────────────────────────────────────
void setup()
{
  Serial.begin(9600);

  pinMode(MQ_DIGITAL_PIN, INPUT);
  pinMode(FLAME_PIN,       INPUT);
  pinMode(BUZZER_PIN,      OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  lcd.init();
  lcd.backlight();
  lcd.clear();

  // --- Welcome screen (5 seconds) ---
  lcd.setCursor(0, 0);
  lcd.print("Welcome         ");
  lcd.setCursor(0, 1);
  lcd.print("Starting...     ");

  Serial.println("================================");
  Serial.println(" SMOKE/GAS + FLAME MONITOR");
  Serial.println("================================");
  Serial.println("Warming up... please wait 5s");

  delay(WELCOME_DURATION_MS);

  // Switch row 1 to "Monitoring.."
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Monitoring..    ");
  lcd.setCursor(0, 1);
  lcd.print("All Clear       ");

  Serial.println("System ready. Monitoring...");
}

// ── loop ──────────────────────────────────────────────
void loop()
{
  unsigned long currentMillis = millis();

  // 1. Read sensors
  int  smokeValue   = analogRead(MQ_ANALOG_PIN);
  int  smokeDigital = digitalRead(MQ_DIGITAL_PIN);
  int  flameValue   = digitalRead(FLAME_PIN);

  // 2. Evaluate smoke/gas
  bool smokeAnalogDetected  = (smokeValue  >= SMOKE_THRESHOLD);
  bool smokeDigitalDetected = (smokeDigital == MQ_DETECTED_LEVEL);
  bool smokeDetected        = smokeAnalogDetected || smokeDigitalDetected;

  // 3. Evaluate flame
  bool flameDetected = (flameValue == FLAME_DETECTED_LEVEL);

  // 4. Raw combined trigger
  bool rawAlarm = smokeDetected || flameDetected;

  // 5. Build current alert message (only when sensors are live)
  if (rawAlarm)
  {
    if (smokeDetected && flameDetected)
      lastAlertMsg = "!! FIRE+GAS ALERT !!";  // 20 chars -> scrolls
    else if (flameDetected)
      lastAlertMsg = "!! FIRE DETECTED !!";   // 19 chars -> scrolls
    else
      lastAlertMsg = "!! SMOKE/GAS ALERT !!"; // 21 chars -> scrolls
  }

  // 6. 10-second debounce logic
  if (rawAlarm)
  {
    alarmActive       = true;
    alarmClearPending = false;
  }
  else
  {
    if (alarmActive)
    {
      if (!alarmClearPending)
      {
        alarmClearPending = true;
        alarmClearStartMs = currentMillis;
      }
      else if (currentMillis - alarmClearStartMs >= ALARM_DEBOUNCE_MS)
      {
        alarmActive       = false;
        alarmClearPending = false;
        lastAlertMsg      = "";
      }
    }
  }

  // 7. Serial Monitor output
  Serial.print("MQ Analog A0: ");
  Serial.print(smokeValue);
  Serial.print(" | MQ D0/D2: ");
  Serial.print(smokeDigital == HIGH ? "HIGH" : "LOW");
  Serial.print(" | Flame D3: ");
  Serial.print(flameValue  == HIGH ? "HIGH" : "LOW");
  Serial.print(" | Smoke/Gas: ");
  Serial.print(smokeDetected ? "DETECTED" : "NORMAL");
  Serial.print(" | Flame: ");
  Serial.print(flameDetected ? "DETECTED" : "NORMAL");
  Serial.print(" | Alarm: ");
  Serial.print(alarmActive ? "ACTIVE" : "OFF");

  if (alarmClearPending)
  {
    unsigned long remaining =
      (ALARM_DEBOUNCE_MS - (currentMillis - alarmClearStartMs)) / 1000UL;
    Serial.print(" | Recovery in: ");
    Serial.print(remaining);
    Serial.print("s");
  }
  Serial.println();

  // 8. LCD row 1 — always "Monitoring.." after startup
  lcd.setCursor(0, 0);
  lcd.print("Monitoring..    ");

  // 9. LCD row 2 — show detection or "All Clear"
  String row2;
  if (alarmActive)
    row2 = lastAlertMsg;   // keep showing detected alert during debounce too
  else
    row2 = "All Clear       "; // 16 chars, static

  updateLcdRow2(row2, currentMillis);

  // 10. Buzzer — active during alarm AND debounce window
  if (alarmActive)
  {
    if (currentMillis - previousBuzzerMillis >= BUZZER_INTERVAL_MS)
    {
      previousBuzzerMillis = currentMillis;
      buzzerState          = !buzzerState;
      digitalWrite(BUZZER_PIN, buzzerState ? HIGH : LOW);
    }
  }
  else
  {
    buzzerState = false;
    digitalWrite(BUZZER_PIN, LOW);
    previousBuzzerMillis = currentMillis;
  }

  delay(50);
}
