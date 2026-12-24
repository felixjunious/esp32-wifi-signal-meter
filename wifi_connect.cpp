#include <Arduino.h>
#include <WiFi.h>
#include "wifi_connect.h"
#include "secrets.h"   
#include <ESPmDNS.h>  

static const char* HOSTNAME = "wifisignalmeter";

void connectWiFi() {
  WiFi.begin(wifiName, wifiPassword);

  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }

  Serial.print("\nConnected to IP Address ");
  Serial.println(WiFi.localIP());

  if (MDNS.begin(HOSTNAME)) {
    Serial.print("Open http://");
    Serial.print(HOSTNAME);
    Serial.print(".local");
  } else {
    Serial.println("mDNS failed to start, use IP address instead");
  }
}