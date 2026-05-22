#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <DHT.h>
#include <Adafruit_BMP280.h>
#include <LiquidCrystal_I2C.h>

// Hava Bilgi Sistemi Prototipi
// Arduino Uno + DHT22 + BMP280 + MQ135 + SD Kart + 16x2 I2C LCD

#define DHT_PIN 2
#define DHT_TYPE DHT22

const int MQ135_PIN = A0;
const int SD_CS_PIN = 10;

const unsigned long MEASUREMENT_INTERVAL_MS = 5000;
unsigned long lastMeasurementTime = 0;

DHT dht(DHT_PIN, DHT_TYPE);
Adafruit_BMP280 bmp;
LiquidCrystal_I2C lcd(0x27, 16, 2);

bool sdReady = false;

void setup() {
  Serial.begin(9600);
  Wire.begin();

  dht.begin();
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Hava Sistemi");
  lcd.setCursor(0, 1);
  lcd.print("Baslatiliyor");

  if (!bmp.begin(0x76)) {
    Serial.println("BMP280 bulunamadi. 0x77 adresi deneniyor.");

    if (!bmp.begin(0x77)) {
      Serial.println("BMP280 sensoru bulunamadi!");
    }
  }

  if (SD.begin(SD_CS_PIN)) {
    sdReady = true;
    Serial.println("SD kart hazir.");
    createCsvHeaderIfNeeded();
  } else {
    Serial.println("SD kart baslatilamadi. Kayit yapilmayacak.");
  }

  delay(1500);
  lcd.clear();
}

void loop() {
  unsigned long currentTime = millis();

  if (currentTime - lastMeasurementTime >= MEASUREMENT_INTERVAL_MS) {
    lastMeasurementTime = currentTime;
    readAndDisplayData();
  }
}

void readAndDisplayData() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  float pressure = bmp.readPressure() / 100.0F;
  int airQualityRaw = analogRead(MQ135_PIN);

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT22 verisi okunamadi!");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("DHT22 Hata");
    return;
  }

  printToSerial(temperature, humidity, pressure, airQualityRaw);
  printToLcd(temperature, humidity, pressure, airQualityRaw);

  if (sdReady) {
    saveToSdCard(temperature, humidity, pressure, airQualityRaw);
  }
}

void printToSerial(float temperature, float humidity, float pressure, int airQualityRaw) {
  Serial.print("Sicaklik: ");
  Serial.print(temperature);
  Serial.print(" C | Nem: ");
  Serial.print(humidity);
  Serial.print(" % | Basinc: ");
  Serial.print(pressure);
  Serial.print(" hPa | MQ135: ");
  Serial.println(airQualityRaw);
}

void printToLcd(float temperature, float humidity, float pressure, int airQualityRaw) {
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temperature, 1);
  lcd.print("C ");
  lcd.print("N:");
  lcd.print(humidity, 0);
  lcd.print("%");

  lcd.setCursor(0, 1);
  lcd.print("P:");
  lcd.print(pressure, 0);
  lcd.print(" MQ:");
  lcd.print(airQualityRaw);
}

void createCsvHeaderIfNeeded() {
  if (!SD.exists("data.csv")) {
    File dataFile = SD.open("data.csv", FILE_WRITE);

    if (dataFile) {
      dataFile.println("time_ms,temperature_c,humidity_percent,pressure_hpa,mq135_raw");
      dataFile.close();
    }
  }
}

void saveToSdCard(float temperature, float humidity, float pressure, int airQualityRaw) {
  File dataFile = SD.open("data.csv", FILE_WRITE);

  if (dataFile) {
    dataFile.print(millis());
    dataFile.print(",");
    dataFile.print(temperature);
    dataFile.print(",");
    dataFile.print(humidity);
    dataFile.print(",");
    dataFile.print(pressure);
    dataFile.print(",");
    dataFile.println(airQualityRaw);
    dataFile.close();
  } else {
    Serial.println("data.csv dosyasi acilamadi!");
  }
}
