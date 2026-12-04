#include <LiquidCrystal.h>

// LCD pin connections: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(2, 3, 4, 5, 6, 7);

const int sensorPin = A0;   // TMP36 sensor
const int ledPin    = 8;    // LED
const int motorPin  = 11;   // Motor control via transistor

float temperatureC = 0;

void setup() {
  lcd.begin(16, 2);          // Initialize 16x2 LCD
  pinMode(ledPin, OUTPUT);
  pinMode(motorPin, OUTPUT);

  Serial.begin(9600);        // Debugging

  lcd.setCursor(0, 0);
  lcd.print("System Ready...");
  delay(1500);
  lcd.clear();
}

void loop() {
  // Read sensor
  int sensorValue = analogRead(sensorPin);
  float voltage = sensorValue * (5.0 / 1023.0);
  temperatureC = (voltage - 0.5) * 100.0;

  // Debugging output
  Serial.print("Sensor: ");
  Serial.print(sensorValue);
  Serial.print("  Voltage: ");
  Serial.print(voltage);
  Serial.print(" V  Temp: ");
  Serial.print(temperatureC);
  Serial.println(" C");

  // Display temperature
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperatureC, 1);
  lcd.print(" C   ");

  // Fan + LED control
  if (temperatureC < 24.0) {
    digitalWrite(ledPin, LOW);
    analogWrite(motorPin, 0);
    lcd.setCursor(0, 1);
    lcd.print("Fan: OFF        ");
  } 
  else if (temperatureC >= 24.0 && temperatureC < 27.0) {
    digitalWrite(ledPin, HIGH);
    analogWrite(motorPin, 85);   // Slow speed
    lcd.setCursor(0, 1);
    lcd.print("Fan: SLOW       ");
  } 
  else if (temperatureC >= 27.0 && temperatureC <= 30.0) {
    digitalWrite(ledPin, HIGH);
    analogWrite(motorPin, 128);  // Medium speed
    lcd.setCursor(0, 1);
    lcd.print("Fan: MEDIUM     ");
  } 
  else if (temperatureC > 30.0) {
    digitalWrite(ledPin, HIGH);
    analogWrite(motorPin, 255);  // Full speed
    lcd.setCursor(0, 1);
    lcd.print("Fan: FULL       ");
  }

  delay(1000);
}
