// Arduino Uno energy meter: ZMPT101B (voltage) + ACS712-30A (current)
// Timer1 samples both channels at 2 kHz; loop() computes Vrms, Irms, P, kWh, cost.

#include <LiquidCrystal.h>

// ---------- Pins ----------
const uint8_t V_PIN = A0;               // ZMPT101B output
const uint8_t I_PIN = A1;               // ACS712 output
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);  // RS, E, D4, D5, D6, D7 (change to match your wiring)

// ---------- Calibration (adjust these) ----------
// Volts per ADC count: set so Vrms matches a multimeter. Placeholder value.
const float VCAL = 0.70;
// ACS712-30A: 66 mV/A, 5 V / 1023 counts -> amps per ADC count
const float ICAL = (5.0 / 1023.0) / 0.066;
const float TARIFF = 8.0;               // currency per kWh
const float MIN_POWER_W = 2.0;          // ignore readings below this (noise)

// ---------- Sampling window ----------
const uint16_t N = 200;                 // samples per window
const float WINDOW_S = N * 0.0005;      // 200 x 0.5 ms = 0.1 s (5 cycles of 50 Hz)

// ---------- Offsets (measured in setup, before the timer starts) ----------
int16_t vOffRaw = 512;
int16_t iOffRaw = 512;

// ---------- Shared with the ISR ----------
volatile int32_t sv2 = 0, si2 = 0, sp = 0;
volatile uint16_t n = 0;
volatile bool windowDone = false;

// ---------- Results ----------
float kWh = 0;
unsigned long lastLcd = 0;

ISR(TIMER1_COMPA_vect) {
  if (windowDone) return;               // hold the window until loop() has copied it
  int16_t v = analogRead(V_PIN) - vOffRaw;
  int16_t i = analogRead(I_PIN) - iOffRaw;
  sv2 += (int32_t)v * v;
  si2 += (int32_t)i * i;
  sp  += (int32_t)v * i;
  if (++n >= N) windowDone = true;
}

void measureOffsets() {
  // Average many readings over whole mains cycles to find the 2.5 V midpoint.
  // Run this with NO load connected to the current sensor.
  long vSum = 0, iSum = 0;
  const int COUNT = 2000;               // about 0.4 s, several full cycles
  for (int k = 0; k < COUNT; k++) {
    vSum += analogRead(V_PIN);
    iSum += analogRead(I_PIN);
  }
  vOffRaw = vSum / COUNT;
  iOffRaw = iSum / COUNT;
}

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  lcd.print("Energy Meter");
  delay(1000);
  lcd.clear();

  measureOffsets();

  noInterrupts();
  sv2 = si2 = sp = 0;
  n = 0;
  windowDone = false;
  TCCR1A = 0;
  TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10);  // CTC, prescaler 64
  TCNT1  = 0;
  OCR1A  = 124;                         // 250 kHz / 125 = 2 kHz
  TIMSK1 = (1 << OCIE1A);               // enable compare-match interrupt
  interrupts();
}

void loop() {
  if (!windowDone) return;

  // Copy the window and restart accumulation
  noInterrupts();
  int32_t a = sv2, b = si2, c = sp;
  sv2 = si2 = sp = 0;
  n = 0;
  windowDone = false;
  interrupts();

  // Convert to real units
  float Vrms = sqrt((float)a / N) * VCAL;
  float Irms = sqrt((float)b / N) * ICAL;
  float P    = ((float)c / N) * VCAL * ICAL;   // real power in watts
  // The op-amp stage inverts the voltage, so a resistive load may give negative P.
  // If so, use: P = -P;

  float S  = Vrms * Irms;                       // apparent power (VA)
  float pf = (S > 0.01) ? P / S : 0;

  if (P < MIN_POWER_W) { P = 0; pf = 0; }
  if (Irms < 0.05)     { Irms = 0; }

  // Integrate energy and compute cost
  kWh += P * WINDOW_S / 3600000.0;
  float cost = kWh * TARIFF;

  // Update LCD and serial about once a second
  if (millis() - lastLcd >= 1000) {
    lastLcd = millis();

    lcd.setCursor(0, 0);
    lcd.print("V:");  lcd.print(Vrms, 0);
    lcd.print(" I:"); lcd.print(Irms, 2);
    lcd.print("   ");

    lcd.setCursor(0, 1);
    lcd.print("P:");  lcd.print(P, 0);
    lcd.print("W ");  lcd.print(kWh, 3);
    lcd.print("kWh ");

    Serial.print("Vrms="); Serial.print(Vrms, 1);
    Serial.print(" Irms="); Serial.print(Irms, 3);
    Serial.print(" P=");    Serial.print(P, 1);
    Serial.print(" PF=");   Serial.print(pf, 2);
    Serial.print(" kWh=");  Serial.print(kWh, 4);
    Serial.print(" cost="); Serial.println(cost, 2);
  }
}