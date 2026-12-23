#include <Arduino.h>
#include <WiFi.h>
#include "wifi_connect.h"
#include "secrets.h"     

void connectWiFi() {
  WiFi.begin(wifiName, wifiPassword);

  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }

  Serial.print("\nConnected to IP Address ");
  Serial.println(WiFi.localIP());
}