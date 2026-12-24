#include <Arduino.h>
#include <WiFi.h>
#include "history.h"


static const int HISTORY_SIZE = 60;
static int8_t samples[HISTORY_SIZE];
static int nextIndex = 0;
static int count = 0;
static unsigned long lastSampleTime = 0;


static void addSample(int8_t rssi){
  samples[nextIndex] = rssi;

  nextIndex = (nextIndex + 1) % HISTORY_SIZE;

  if (count < HISTORY_SIZE){
    count++;
  }
}


void updateHistory() {
  unsigned long now = millis();

  if (now - lastSampleTime >= 2000){
    addSample(WiFi.RSSI());
    lastSampleTime = now;
  }
}

int historyCount() {
  return count;
}

int8_t historyAt(int i) {
  if (i < 0 || i >= count){
    return 0;
  }

  int oldest = (nextIndex - count + HISTORY_SIZE) % HISTORY_SIZE;

  return samples[(oldest + i) % HISTORY_SIZE];
}
