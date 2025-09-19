#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Voltage sensor pin
int voltageSensorPin = A0;

// Voltage divider ratio (your module is ~5:1)
float dividerRatio = 5.0;

// Known load resistor (in series with LEDs)
float loadResistor = 330.0; // ohms

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Solar Monitor");
  delay(1500);
}

void loop() {
  // Read raw analog value
  int rawValue = analogRead(voltageSensorPin);

  // Convert to actual voltage
  float pinVoltage = rawValue * (5.0 / 1023.0);
  float actualVoltage = pinVoltage * dividerRatio;

  // Calculate current (I = V / R)
  float current = actualVoltage / loadResistor; // in Amps

  // Calculate power (P = V * I)
  float power = actualVoltage * current; // in Watts

  // --- Serial Monitor Output ---
  Serial.print("Voltage: ");
  Serial.print(actualVoltage, 2);
  Serial.println(" V");

  Serial.print("Current: ");
  Serial.print(current * 1000, 2); // mA
  Serial.println(" mA");

  Serial.print("Power: ");
  Serial.print(power * 1000, 2); // mW
  Serial.println(" mW");

  Serial.println("-----------------------");

  // --- LCD Output ---
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("V:");
  lcd.print(actualVoltage, 1);
  lcd.print(" I:");
  lcd.print(current * 1000, 0); // mA
  lcd.print("mA");

  lcd.setCursor(0, 1);
  lcd.print("P:");
  lcd.print(power * 1000, 0); // mW
  lcd.print(" mW");

  delay(1000);
}
