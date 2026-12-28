/*
 * Systeme d'irrigation automatique (projet de fin d'etudes)
 * Carte : Arduino Uno
 * Materiel : DHT11, capteur d'humidite du sol, relais + pompe,
 *            buzzer, LCD 16x2 I2C
 */
#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Broches
const uint8_t DHT_PIN    = 2;
const uint8_t SOIL_PIN   = A0;
const uint8_t RELAY_PIN  = 7;
const uint8_t BUZZER_PIN = 8;

// Seuils
const int   MIN_SOIL_HUMIDITY = 40;    // % : sol sec
const int   HOT_SOIL_HUMIDITY = 70;    // % : limite par temps chaud
const float HIGH_TEMP         = 35.0;  // deg C
const float CRITICAL_TEMP     = 40.0;  // deg C

// Durees (ms)
const unsigned long CRITICAL_WATERING_MS = 8000;
const unsigned long NORMAL_WATERING_MS   = 5000;
const unsigned long BEEP_MS              = 2000;
const unsigned long ERROR_BEEP_MS        = 1000;
const unsigned long LOOP_PERIOD_MS       = 10000;

DHT dht(DHT_PIN, DHT11);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);
  dht.begin();
  lcd.init();
  lcd.backlight();

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  lcd.setCursor(0, 0);
  lcd.print("Systeme pret...");
  delay(2000);
}

void loop() {
  float temperature = dht.readTemperature();
  int soilHumidity = map(analogRead(SOIL_PIN), 1023, 0, 0, 100);

  if (isnan(temperature)) {
    handleSensorError();
    delay(ERROR_BEEP_MS);
    return;
  }

  updateDisplay(temperature, soilHumidity);

  if (temperature >= CRITICAL_TEMP) {
    water(CRITICAL_WATERING_MS, "Critique : refroidissement");
  } else if (temperature >= HIGH_TEMP && soilHumidity < HOT_SOIL_HUMIDITY) {
    water(NORMAL_WATERING_MS, "Prevention : temperature elevee");
  } else if (soilHumidity < MIN_SOIL_HUMIDITY) {
    water(NORMAL_WATERING_MS, "Irrigation : sol sec");
  } else {
    Serial.println("Conditions optimales");
  }

  delay(LOOP_PERIOD_MS);
}

// Active la pompe pendant la duree demandee, puis signale la fin
void water(unsigned long durationMs, const char *message) {
  Serial.println(message);
  digitalWrite(RELAY_PIN, HIGH);
  delay(durationMs);
  digitalWrite(RELAY_PIN, LOW);
  beep(BEEP_MS);
}

void beep(unsigned long durationMs) {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(durationMs);
  digitalWrite(BUZZER_PIN, LOW);
}

void handleSensorError() {
  lcd.clear();
  lcd.print("Erreur capteur!");
  beep(ERROR_BEEP_MS);
}

void updateDisplay(float temperature, int soilHumidity) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature, 1);
  lcd.print("C ");
  if (temperature >= CRITICAL_TEMP) {
    lcd.print("CRIT");
  } else if (temperature >= HIGH_TEMP) {
    lcd.print("HIGH");
  }
  lcd.setCursor(0, 1);
  lcd.print("HumSol: ");
  lcd.print(soilHumidity);
  lcd.print("%");
}
