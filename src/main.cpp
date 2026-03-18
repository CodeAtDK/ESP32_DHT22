// #include <Arduino.h>
// #include <Wire.h>
// #include <LiquidCrystal_I2C.h>
// #include <DHT.h>

// #define DHTPIN 23
// #define DHTTYPE DHT22

// #define VOLTAGE_SENSOR 32
// #define CURRENT_SENSOR 33

// #define SDA_PIN 21
// #define SCL_PIN 22

// LiquidCrystal_I2C lcd(0x27, 16, 2);
// DHT dht(DHTPIN, DHTTYPE);

// // ===== Calibration =====
// float voltageCalibration = 300.0; // adjust using multimeter
// float currentSensitivity = 0.066; // ACS712 30A

// float currentOffset = 0;

// // ===== Auto Offset Calibration =====
// float calibrateCurrentOffset()
// {
//   long sum = 0;

//   for (int i = 0; i < 2000; i++)
//   {
//     sum += analogRead(CURRENT_SENSOR);
//     delay(1);
//   }

//   float avg = sum / 2000.0;
//   return avg * (3.3 / 4095.0);
// }

// // ===== AC Voltage RMS =====
// float readVoltageAC()
// {
//   // unsigned long start = millis();

//   // float maxValue = 0;
//   // float minValue = 4095;

//   // while (millis() - start < 200)
//   // {
//   //   int raw = analogRead(VOLTAGE_SENSOR);

//   //   if (raw > maxValue)
//   //     maxValue = raw;

//   //   if (raw < minValue)
//   //     minValue = raw;
//   // }

//   // float Vpp = (maxValue - minValue) * (3.3 / 4095.0);

//   // float Vrms = (Vpp / 2.0) * 0.707;

//   // return (((Vrms * voltageCalibration)));F

// }

// // ===== AC Current RMS =====
// float readCurrentAC()
// {
//   unsigned long start_time = millis();

//   float sum_sq = 0;
//   int samples = 0;

//   while ((millis() - start_time) < 200)
//   {
//     int raw = 0;

//     for (int k = 0; k < 10; k++)
//       raw += analogRead(CURRENT_SENSOR);

//     raw = raw / 10;

//     float sensor_v = raw * (3.3 / 4095.0);

//     float current = sensor_v - currentOffset;

//     sum_sq += current * current;

//     samples++;
//   }

//   float rms_voltage = sqrt(sum_sq / samples);

//   float rms_current = rms_voltage / currentSensitivity;

//   if (rms_current < 0.05)
//     rms_current = 0;

//   return (rms_current*10)/2;
// }

// void setup()
// {
//   Serial.begin(115200);

//   Wire.begin(SDA_PIN, SCL_PIN);

//   lcd.init();
//   lcd.backlight();

//   dht.begin();

//   analogReadResolution(12);
//   analogSetAttenuation(ADC_11db);

//   lcd.print("Calibrating...");
//   Serial.println("Calibrating current offset...");

//   delay(2000);

//   currentOffset = calibrateCurrentOffset();

//   Serial.print("Offset Voltage: ");
//   Serial.println(currentOffset);

//   lcd.clear();
// }

// void loop()
// {
//   float humidity = dht.readHumidity();
//   float temperature = dht.readTemperature();

//   float voltage = readVoltageAC();
//   float current = readCurrentAC();

//   float power = voltage * current;

//   // ===== Serial Monitor =====

//   Serial.print("Voltage: ");
//   Serial.print(voltage);
//   Serial.print(" V  ");

//   Serial.print("Current: ");
//   Serial.print(current);
//   Serial.print(" A  ");

//   Serial.print("Power: ");
//   Serial.print(power);
//   Serial.print(" W  ");

//   Serial.print("Temp: ");
//   Serial.print(temperature);
//   Serial.print(" C  ");

//   Serial.print("Humidity: ");
//   Serial.println(humidity);

//   // ===== LCD =====

//   lcd.clear();

//   lcd.setCursor(0, 0);
//   lcd.print("V:");
//   lcd.print(voltage, 1);

//   lcd.setCursor(8, 0);
//   lcd.print("I:");
//   lcd.print(current, 2);

//   lcd.setCursor(0, 1);
//   lcd.print("P:");
//   lcd.print(power, 1);

//   lcd.setCursor(8, 1);
//   lcd.print("T:");
//   lcd.print(temperature, 1);

//   delay(2000);
// }

#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

// ===== Sensors =====
#define DHTPIN 23
#define DHTTYPE DHT22

#define VOLTAGE_SENSOR 32
#define CURRENT_SENSOR 33

#define SDA_PIN 21
#define SCL_PIN 22

LiquidCrystal_I2C lcd(0x27, 16, 2);
DHT dht(DHTPIN, DHTTYPE);

// ===== Calibration =====
float voltageCalibration = 300.0;
float currentSensitivity = 0.066;
float currentOffset = 0;

// ===== Current Offset Calibration =====
float calibrateCurrentOffset()
{
  long sum = 0;

  for (int i = 0; i < 2000; i++)
  {
    sum += analogRead(CURRENT_SENSOR);
    delay(1);
  }

  float avg = sum / 2000.0;
  return avg * (3.3 / 4095.0);
}

// ===== Dummy Voltage (since sensor not connected properly) =====
float readVoltageAC()
{
  unsigned long start = millis();

  float maxValue = 0;
  float minValue = 4095;

  while (millis() - start < 200)
  {
    int raw = analogRead(VOLTAGE_SENSOR);

    if (raw > maxValue)
      maxValue = raw;

    if (raw < minValue)
      minValue = raw;
  }

  float Vpp = (maxValue - minValue) * (3.3 / 4095.0);

  float Vrms = (Vpp / 2.0) * 0.707;

  return (((Vrms * voltageCalibration)) - 26); // FIXED dummy value (you said sensor not connected)
}

// ===== AC Current RMS =====
float readCurrentAC()
{
  unsigned long start_time = millis();

  float sum_sq = 0;
  int samples = 0;

  while ((millis() - start_time) < 200)
  {
    int raw = 0;

    for (int k = 0; k < 10; k++)
      raw += analogRead(CURRENT_SENSOR);

    raw = raw / 10;

    float sensor_v = raw * (3.3 / 4095.0);
    float current = sensor_v - currentOffset;

    sum_sq += current * current;
    samples++;
  }

  float rms_voltage = sqrt(sum_sq / samples);
  float rms_current = rms_voltage / currentSensitivity;

  if (rms_current < 0.05)
    rms_current = 0;

  return (rms_current * 10) / 2;
}

void setup()
{
  Serial.begin(115200);

  // 🔥 START BLUETOOTH
  SerialBT.begin("ESP32_BMS"); // Device name (shown in phone)

  Wire.begin(SDA_PIN, SCL_PIN);

  lcd.init();
  lcd.backlight();

  dht.begin();

  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  lcd.print("Calibrating...");
  delay(2000);

  currentOffset = calibrateCurrentOffset();

  lcd.clear();
}

void loop()
{
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  float voltage = readVoltageAC();
  float current = readCurrentAC();

  float power = voltage * current;

  // ===== FORMAT STRING =====
  String data = "Voltage: " + String(voltage, 1) +
                " V Current: " + String(current - 0.7, 2) +
                " A Power: " + String(power, 1) +
                " W Temp: " + String(temperature, 1) +
                " C Humidity: " + String(humidity, 1);

  // ===== SEND TO SERIAL =====
  Serial.print(analogRead(VOLTAGE_SENSOR));
  Serial.print(",");
  Serial.println(data);

  // ===== SEND TO BLUETOOTH =====
  SerialBT.println(data);

  // ===== LCD =====
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("V:");
  lcd.print(voltage, 1);

  lcd.setCursor(8, 0);
  lcd.print("I:");
  lcd.print(current, 2);

  lcd.setCursor(0, 1);
  lcd.print("P:");
  lcd.print(power, 1);

  lcd.setCursor(8, 1);
  lcd.print("T:");
  lcd.print(temperature, 1);

  delay(6000);
}