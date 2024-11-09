#include <SPI.h>
#include <LoRa.h>
#include <DHT.h>
// Define pins for LoRa module
#define NSS 10  // Chip select pin
#define RST 9   // Reset pin
#define DIO0 2  // IRQ pin
#define RAIN_PIN A0
#define MOISTURE_PIN A1
#define DHT_PIN 8
#define API_KEY "5KJ1XH0QPSG84385"
#define DHTTYPE DHT11
DHT dht(DHT_PIN, DHTTYPE);
void setup() {
  Serial.begin(9600);
  dht.begin();
  LoRa.setPins(NSS, RST, DIO0);
  LoRa.begin(865E6);
  pinMode(MOISTURE_PIN, INPUT);
  pinMode(RAIN_PIN, INPUT);
  delay(200);
}

float temperatureValue, humidityValue, moistureValue, rainValue;
void loop() {
  getValuesFromSensor();
  printOnSerial();
  sendToLoRa();
  delay(1000);  // Send data every second
}
void getValuesFromSensor() {
  // Read Temperature and Humidity
  temperatureValue = dht.readTemperature();
  humidityValue = dht.readHumidity();
  if (isnan(humidityValue) || isnan(temperatureValue)) {
    humidityValue = 0;
    temperatureValue = 0;
  }
  // Read Moisture Sensor
  moistureValue = 100 - ((analogRead(MOISTURE_PIN) / 1023.0) * 100);
  rainValue = analogRead(RAIN_PIN);
}
void sendToLoRa() {
  String url = "GET https://api.thingspeak.com/update?api_key=" + String(API_KEY) +
               "&field1=" + String(temperatureValue) +
               "&field2=" + String(humidityValue) +
               "&field3=" + String(moistureValue) +
               "&field4=" + String(rainValue) ;
  LoRa.beginPacket();
  LoRa.print(url);
  LoRa.endPacket();
}
void printOnSerial() {
  Serial.print("Temperature: ");
  Serial.print(temperatureValue);
  Serial.print(" C, Humidity: ");
  Serial.print(humidityValue);
  Serial.print(" %, Moisture: ");
  Serial.print(moistureValue);
  Serial.print(" %, Rain: ");
  Serial.println(rainValue);
}
