/*
  Weather Station
  Author: Atsunyo Gordon Dzidzor Koku
  Created: Friday, March 21, 2025, 9:55:46 AM
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// Set the LCD address to 0x27 or your specific address
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Define DHT sensor pin and type
#define DHTPIN 2
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// Define buzzer and button pins
#define BUZZER1 3
#define BUZZER2 4
#define BUZZER3 5
#define BUTTON 6

float humidity;
float temperature;

// Temperature and humidity thresholds
const float TEMP_THRESHOLD = 30.0; // 30°C
const float HUM_THRESHOLD = 70.0;  // 70%

// Alert state
bool isAlertActive = false;
bool stopAlert = false;
bool ignoreSensorValues = false;
float lastValidTemp = -100; // Initialize to an impossible value
float lastValidHum = -100;

void setup() {
  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.clear();

  // Initialize DHT sensor
  dht.begin();

  // Set buzzer and button pins
  pinMode(BUZZER1, OUTPUT);
  pinMode(BUZZER2, OUTPUT);
  pinMode(BUZZER3, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP); // Use internal pull-up resistor

  // Print welcome message
  lcd.setCursor(0, 0);
  lcd.print("Weather Station");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Welcome");
  lcd.setCursor(0, 1);
  lcd.print("Ms. Nadia");
  delay(2000);
  lcd.clear();
}

void loop() {
  readQuantities();

  // Check for sensor errors
  if (isnan(humidity) || isnan(temperature)) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error");
    delay(2000);
    return;
  }

  if (ignoreSensorValues && (abs(temperature - lastValidTemp) || abs(humidity - lastValidHum)) < 0.1) {
    updateQuantities();
    return;
  } else {
    ignoreSensorValues = false;
    lastValidTemp = temperature;
    lastValidHum = humidity;
  }

  updateQuantities();
  checkAlerts();
  checkButtonStatus();
}

void checkAlerts() {
  if (stopAlert) return;

  if (temperature > TEMP_THRESHOLD && humidity > HUM_THRESHOLD) {
    triggerAlert("Critical Alert!");
  } else if (temperature > TEMP_THRESHOLD) {
    triggerAlert("It's Sunny!");
  } else if (humidity > HUM_THRESHOLD) {
    triggerAlert("Chances of Rain!");
  }
}

void triggerAlert(const char *alertMessage) {
  isAlertActive = true;
  while (isAlertActive) {
    ringTone();
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(alertMessage);
    delay(1500);
    updateQuantities();
    delay(3000);
    checkButtonStatus();
  }
}

void stopAllAlerts() {
  noTone(BUZZER1);
  noTone(BUZZER2);
  noTone(BUZZER3);
  isAlertActive = false;
}

void updateQuantities() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature);
  lcd.print(" C");
  lcd.setCursor(0, 1);
  lcd.print("Hum: ");
  lcd.print(humidity);
  lcd.print(" %");
  delay(1000);
}

void ringTone() {
  playTone(BUZZER1, 523, 300); // C5
  playTone(BUZZER2, 523, 300); // C5
  playTone(BUZZER1, 523, 300); // C5
  playTone(BUZZER3, 415, 1000); // G#4
  delay(500);

  playTone(BUZZER1, 523, 300); // C5
  playTone(BUZZER2, 523, 300); // C5
  playTone(BUZZER1, 523, 300); // C5
  playTone(BUZZER3, 392, 1000); // G4
  delay(1000);
}

void playTone(int buzzerPin, int frequency, int duration) {
  tone(buzzerPin, frequency, duration);
  delay(duration);
  noTone(buzzerPin);
}

void checkButtonStatus() {
  if (digitalRead(BUTTON) == LOW) {
    stopAllAlerts();
    stopAlert = true;
    ignoreSensorValues = true; // Ignore sensor values until temp changes
    for (int i = 0; i < 2; i++) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Alerts Stopped");
      delay(2000);
      updateQuantities();
      delay(2000);
    }
    stopAlert = false;
  }
}

void readQuantities() {
  humidity = dht.readHumidity();
  temperature = dht.readTemperature();
}