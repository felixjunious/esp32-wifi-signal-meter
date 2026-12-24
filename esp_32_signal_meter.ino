#include "meter.h"
#include "wifi_connect.h"
#include "web.h"
#include "history.h"

void setup(){
  Serial.begin(115200);
  delay(1000);
  Serial.println();

  setupMeter();
  connectWiFi();
  setupWeb();
}


void loop(){
  handleWeb();
  updateMeter();

  if (meterOn){
    updateHistory();
  }
 
}