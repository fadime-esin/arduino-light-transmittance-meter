/*
 * Arduino Light Transmittance Meter
 *
 * Measures how much light passes through a liquid sample, as a percentage
 * of a reference sample.
 *
 *  - Button 1 (D8): measure the reference (e.g. clean water / empty bottle)
 *  - Button 2 (D9): measure a sample and show its transmittance in %
 *
 * Hardware: Arduino Uno, 16x2 LCD (4-bit mode), LDR + 10k voltage divider on A0,
 *           LED light source on D2, two push buttons (internal pull-ups).
 */

#include <LiquidCrystal.h>

#define BTN_REFERENCE 8
#define BTN_MEASURE   9
#define LED_PIN       2
#define LDR_PIN       A0
#define SAMPLE_COUNT  16   // readings averaged per measurement

const int rs = 12, en = 11, d4 = 7, d5 = 6, d6 = 5, d7 = 4;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

int reference = 0;
bool hasReference = false;

// Average several ADC readings to reduce noise.
int readLdrAverage() {
  long total = 0;
  for (int i = 0; i < SAMPLE_COUNT; i++) {
    total += analogRead(LDR_PIN);
    delay(5);
  }
  return total / SAMPLE_COUNT;
}

void setup() {
  pinMode(BTN_REFERENCE, INPUT_PULLUP);
  pinMode(BTN_MEASURE, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  pinMode(LDR_PIN, INPUT);
  digitalWrite(LED_PIN, HIGH);   // light source stays on

  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("System Ready");
}

void loop() {
  digitalWrite(LED_PIN, HIGH);

  // --- Reference measurement ---
  if (digitalRead(BTN_REFERENCE) == LOW) {
    lcd.clear();
    lcd.print("Measuring ref...");
    delay(50);                    // debounce

    reference = readLdrAverage();
    if (reference == 0) {
      reference = 1;              // avoid division by zero
    }
    hasReference = true;

    delay(300);
    lcd.clear();
    lcd.print("Reference:");
    lcd.setCursor(0, 1);
    lcd.print(reference);
  }

  // --- Sample measurement ---
  if (digitalRead(BTN_MEASURE) == LOW) {
    delay(50);                    // debounce
    if (!hasReference) {
      lcd.clear();
      lcd.print("Error: no ref!");
      lcd.setCursor(0, 1);
      lcd.print("Press button 1");
      return;
    }

    lcd.clear();
    lcd.print("Measuring...");
    int sample = readLdrAverage();
    // Cast to long before multiplying: sample * 100 can exceed the
    // 16-bit int range (32767) on the Arduino Uno.
    int transmittance = (long)sample * 100 / reference;

    delay(300);
    lcd.clear();
    lcd.print("Permeability:");
    lcd.setCursor(0, 1);
    lcd.print(transmittance);
    lcd.print(" %");
  }
}
