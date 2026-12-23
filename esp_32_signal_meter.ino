#include <WiFi.h>
#include <WebServer.h>
#include "secrets.h"

const int ledPin = 2;
bool ledOn = false;

WebServer server(80); // Create a server object on port 80, the normal web port


void handleRoot(){
  String page = "<h1>Hello</h1>";

  // Light text
  page += "<p>Light: <span id=\"light\">";
  if (ledOn)
    page += "ON";
  else
    page += "OFF";
  page += "</span></p>";

  // Signal text
  page += "<p>Signal: <span id=\"rssi\">";
  page += WiFi.RSSI();
  page += "</span> dBm</p>";

  // Buttons
  page += "<a href=\"/on\">ON</a> <a href=\"/off\">OFF</a>";

  // Update the values every 2 seconds
  page += R"(
<script>
setInterval(async () => {
  const res = await fetch('/status');
  const data = await res.json();
  document.getElementById('light').textContent = data.ledOn ? 'ON' : 'OFF';
  document.getElementById('rssi').textContent = data.rssi;
}, 2000);
</script>
)";

  server.send(200, "text/html", page);
}

void handleOn(){
  // Turn on light
  digitalWrite(ledPin, HIGH);
  ledOn = true;

  // Reply to browser
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleOff(){
  // Turn off light
  digitalWrite(ledPin, LOW);
  ledOn = false;

  // Reply to browser
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleStatus(){
  String json = "{\"ledOn\": ";
  json += ledOn ? "true": "false";
  json += ", \"rssi\": ";
  json += WiFi.RSSI();
  json += "}";

  server.send(200, "application/json", json);
}

void setup() {
  // Start up
  Serial.begin(115200);
  delay(1000);
  Serial.println();

  // Setup pin
  pinMode(ledPin, OUTPUT);

  // Connect to WiFi
  WiFi.begin(wifiName, wifiPassword);

  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED){
    Serial.print(".");
    delay(500);
  }

  Serial.print("\nConnected to IP Address ");
  Serial.println(WiFi.localIP());

  // Setup Web Server
  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);
  server.on("/status", handleStatus);

  // Start the server
  server.begin();
}

void loop() {
  server.handleClient();
}
