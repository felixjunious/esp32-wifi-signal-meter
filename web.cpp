#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "web.h"
#include "meter.h"
#include "index_html.h"
#include "history.h"


static WebServer server(80);

static void redirectHome(){
  server.sendHeader("Location", "/");
  server.send(303);
}

static void handleRoot(){
  server.send(200, "text/html", INDEX_HTML);
}

static void handleOn(){
  meterOn = true;
  redirectHome();
}

static void handleOff(){
  meterOn = false;
  redirectHome();
}

static void handleLedOn() {
  ledEnabled = true;
  redirectHome();
}

static void handleLedOff() {
  ledEnabled = false;
  redirectHome();
}

static void handleStatus() {
  String json = "{\"meterOn\": ";
  json += meterOn ? "true" : "false";
  json += ", \"ledEnabled\": ";
  json += ledEnabled ? "true" : "false";
  json += ", \"rssi\": ";
  if (meterOn) {
    json += WiFi.RSSI();
  } else {
    json += "null";        
  }
  json += "}";

  server.send(200, "application/json", json);
}

static void handleHistory(){
  String json = "[";

  for (int i = 0; i < historyCount(); i++){
    if (i > 0){
      json += ","; 
    }
    json += (int)historyAt(i);
  }
  json += "]";

  server.send(200, "application/json", json);
}

void setupWeb() {
  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);
  server.on("/led/on", handleLedOn);
  server.on("/led/off", handleLedOff);
  server.on("/status", handleStatus);
  server.on("/history", handleHistory);
  server.begin();
}

void handleWeb() {
  server.handleClient();
}


