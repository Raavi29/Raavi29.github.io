/*
  Smart Agriculture System - Soil Moisture (Arduino Cloud + 3D dashboard)
  Board  : NodeMCU 1.0 (ESP-12E Module)
  Sensor : YL-69 probe + LM393 module

  WIRING
    Soil module VCC -> 3V3    GND -> GND    AO -> A0    DO -> D5 (optional)

  CLOUD VARIABLES
    moisturePercent  Integer           Read Only
    rawValue         Integer           Read Only
    needsWater       Boolean           Read Only
    soilStatus       Character String  Read Only

  THINGSPEAK (view the 3D dashboard from any network)
    1. Create a free account at thingspeak.mathworks.com
    2. Channels > New Channel. Tick Field 1-4 and name them:
         Field 1 = Moisture %   Field 2 = Raw
         Field 3 = Needs Water  Field 4 = Digital Dry
    3. Save. Copy the Write API Key into THINGSPEAK_WRITE_KEY below.
    4. In the 3D dashboard enter the Channel ID and the Read API Key.

  SAME WI-FI
    The NodeMCU also hosts the 3D dashboard on the local Wi-Fi.
    After upload, open the Serial Monitor (9600 baud) and look for:
      Dashboard: http://192.168.x.x
*/

#include "thingProperties.h"
#include <ESP8266WebServer.h>
#include <ESP8266HTTPClient.h>

// ---------------- ThingSpeak ----------------
const char* THINGSPEAK_WRITE_KEY = "PASTE_WRITE_API_KEY";
const unsigned long THINGSPEAK_INTERVAL_MS = 20000;  // free account: min 15 s
unsigned long lastThingSpeak = 0;

// ---------------- Pins ----------------
const int MOISTURE_AO_PIN = A0;
const int MOISTURE_DO_PIN = D5;

// ---------------- Calibration ----------------
int DRY_VALUE = 1023;             // raw reading in dry air
int WET_VALUE = 350;              // raw reading in water
const int DRY_ALERT_PERCENT = 30;

// ---------------- Timing ----------------
const unsigned long READ_INTERVAL_MS = 3000;
const int SAMPLES = 10;
unsigned long lastRead = 0;

ESP8266WebServer web(80);
bool webStarted = false;
bool digitalDry = false;

const char DASHBOARD_HTML[] PROGMEM = R"rawliteral(
  ... full HTML/CSS/JavaScript of the 3D dashboard (about 17 KB) ...
)rawliteral";

int readMoistureRaw() {
  long total = 0;
  for (int i = 0; i < SAMPLES; i++) {
    total += analogRead(MOISTURE_AO_PIN);
    delay(5);
  }
  return total / SAMPLES;
}

void updateReadings() {
  rawValue = readMoistureRaw();
  moisturePercent = constrain(map(rawValue, DRY_VALUE, WET_VALUE, 0, 100), 0, 100);
  needsWater = (moisturePercent < DRY_ALERT_PERCENT);

  if (moisturePercent < DRY_ALERT_PERCENT) soilStatus = "Dry - needs water";
  else if (moisturePercent < 70)           soilStatus = "Moist - good";
  else                                     soilStatus = "Wet";

  digitalDry = (digitalRead(MOISTURE_DO_PIN) == HIGH);  // LM393: HIGH = dry

  Serial.print("Raw: ");          Serial.print(rawValue);
  Serial.print("  Moisture: ");   Serial.print(moisturePercent);
  Serial.print(" %  Status: ");   Serial.print(soilStatus);
  Serial.print("  DO: ");         Serial.println(digitalDry ? "DRY" : "WET");
}

void sendToThingSpeak() {
  if (WiFi.status() != WL_CONNECTED) return;
  if (String(THINGSPEAK_WRITE_KEY) == "PASTE_WRITE_API_KEY") return;
  WiFiClient client;
  HTTPClient http;
  String url = String("http://api.thingspeak.com/update?api_key=") + THINGSPEAK_WRITE_KEY +
               "&field1=" + String(moisturePercent) +
               "&field2=" + String(rawValue) +
               "&field3=" + String(needsWater ? 1 : 0) +
               "&field4=" + String(digitalDry ? 1 : 0);
  http.setTimeout(4000);
  if (http.begin(client, url)) {
    int code = http.GET();
    String body = http.getString();
    Serial.print("ThingSpeak: ");
    Serial.println((code == 200 && body != "0") ? "sent (entry " + body + ")"
                                                : "failed, code " + String(code));
    http.end();
  }
}

void handleRoot() {
  web.send_P(200, "text/html", DASHBOARD_HTML);
}

void handleData() {
  String json = "{\"raw\":" + String(rawValue) +
                ",\"percent\":" + String(moisturePercent) +
                ",\"digital\":\"" + String(digitalDry ? "DRY" : "WET") + "\"" +
                ",\"status\":\"" + soilStatus + "\"}";
  web.sendHeader("Access-Control-Allow-Origin", "*");
  web.sendHeader("Cache-Control", "no-store");
  web.send(200, "application/json", json);
}

void startWebOnceConnected() {
  if (webStarted || WiFi.status() != WL_CONNECTED) return;
  web.on("/", handleRoot);
  web.on("/data", handleData);
  web.begin();
  webStarted = true;
  Serial.print("Dashboard: http://");
  Serial.println(WiFi.localIP());
}

void setup() {
  Serial.begin(9600);
  delay(1500);
  pinMode(MOISTURE_DO_PIN, INPUT);

  initProperties();
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);
  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();
}

void loop() {
  ArduinoCloud.update();          // keep this first
  startWebOnceConnected();        // starts the dashboard once Wi-Fi is up
  if (webStarted) web.handleClient();

  if (millis() - lastRead >= READ_INTERVAL_MS) {
    lastRead = millis();
    updateReadings();
  }

  if (millis() - lastThingSpeak >= THINGSPEAK_INTERVAL_MS) {
    lastThingSpeak = millis();
    sendToThingSpeak();
  }

  static unsigned long lastIpPrint = 0;  // reprint the address every 60 s
  if (webStarted && millis() - lastIpPrint > 60000) {
    lastIpPrint = millis();
    Serial.print("Dashboard: http://");
    Serial.println(WiFi.localIP());
  }
}
