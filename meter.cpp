#include <Arduino.h>
#include <WiFi.h>
#include "meter.h"

bool meterOn = false;
bool ledEnabled = false;

static const int ledPin = 2;
static unsigned long lastBlinkTime = 0;
static bool blinkLit = false;


void setupMeter(){
  pinMode(ledPin, OUTPUT);
}

void updateMeter(){
  unsigned long now = millis();

  if (meterOn && ledEnabled){
    // Constrain the led to blink within the range of these signal
    int rssi = constrain(WiFi.RSSI(), -90, -30);
    unsigned long interval = map(rssi, -90, -30, 1000, 10);

    if (now - lastBlinkTime >= interval){
      blinkLit = !blinkLit;
      digitalWrite(ledPin, blinkLit);
      lastBlinkTime = now;
    }
  } else {
    blinkLit = false;
    digitalWrite(ledPin, blinkLit);
  }
}