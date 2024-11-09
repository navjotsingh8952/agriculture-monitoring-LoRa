#include <SPI.h>
#include <LoRa.h>

#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClient.h>
#include <WiFiClientSecure.h>
#define SSID "ADMIN12345"
#define PASS "ADMIN12345"
HTTPClient http;
WiFiClient wifiClient;
//define the pins used by the transceiver module
#define ss 5
#define rst 14
#define dio0 2
void setup() {
  Serial.begin(9600);
  while (!Serial);
  Serial.println("LoRa Receiver");
  //setup LoRa transceiver module
  LoRa.setPins(ss, rst, dio0);

  while (!LoRa.begin(915E6)) {
    Serial.println(".");
    delay(500);
  }
  Serial.println("LoRa Initializing OK!");
  initWiFi();
}

void loop() {
  // try to parse packet
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    // received a packet
    Serial.print("Received packet '");
    // read packet
    while (LoRa.available()) {
      String LoRaData = LoRa.readString();
      Serial.print(LoRaData);
      sendDataToServer(LoRaData);
    }

    // print RSSI of packet
    Serial.print("' with RSSI ");
    Serial.println(LoRa.packetRssi());
  }
}
void sendDataToServer(String url) {
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println(url);
    WiFiClientSecure client;
    client.setInsecure();  // Skip SSL certificate verification (not recommended for production)
    HTTPClient https;
    https.begin(client, url);  // Specify the URL and client
    int code = https.GET();
    if (code == 200) {
      String payload = https.getString();
      Serial.println(payload);
      https.end();  // Close the connection
    } else {
      Serial.print("HTTP GET request failed with code: ");
      Serial.println(code);
      https.end();  // Close the connection
    }
  } else {
    initWiFi();
  }
}
void initWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, PASS);
  unsigned long s_time = millis();
  Serial.println("Connecting to WiFi ..");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print('.');
    if (millis() - s_time > 5000)
      break;
    delay(500);
  }
  Serial.print("WiFi Connected ");
  Serial.println(WiFi.localIP());
}
