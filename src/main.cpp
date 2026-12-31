#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <LittleFS.h>

const char* Page = R"rawliteral(
<!DOCTYPE html>
<style>
  body { font-family: sans-serif; margin: 10px; }
  p { display: flex; flex-wrap: wrap; gap: 8px; }
  p a { flex: 1 1 90px; }
  button { width: 100%; padding: 14px; font-size: 16px; }
  svg, img { max-width: 100%; height: auto; }
</style>
<meta name="viewport" content="width=device-width, initial-scale=1">
<h1>Click-Clack</h1>
<img src="/gleisplan.png" style="max-width:100%">
<p>
  <a href="/toggle?relay=1"><button>Relay 1</button></a>
  <a href="/toggle?relay=2"><button>Relay 2</button></a>
  <a href="/toggle?relay=3"><button>Relay 3</button></a>
  <a href="/toggle?relay=4"><button>Relay 4</button></a>
  <a href="/toggle?relay=5"><button>Relay 5</button></a>
</p>
<p>
  <a href="/toggle?relay=6"><button>Relay 6</button></a>
  <a href="/toggle?relay=7"><button>Relay 7</button></a>
  <a href="/toggle?relay=8"><button>Relay 8</button></a>
  <a href="/toggle?relay=9"><button>Relay 9</button></a>
  <a href="/toggle?relay=10"><button>Relay 10</button></a>
</p>
<p>
  <a href="/toggle?relay=11"><button>Relay 11</button></a>
  <a href="/toggle?relay=12"><button>Relay 12</button></a>
  <a href="/toggle?relay=13"><button>Relay 13</button></a>
  <a href="/toggle?relay=14"><button>Relay 14</button></a>
  <a href="/toggle?relay=15"><button>Relay 15</button></a>
</p>
<p>
  <a href="/toggle?relay=0"><button>Apply</button></a>
)rawliteral";

const char* ssid = "Click-Clack";
const char* password = "Click-Clack";

int pin_relay_1 = 13;
int pin_relay_2 = 14;
int pin_relay_3 = 17;
int pin_relay_4 = 18;
int pin_relay_5 = 19;
int pin_relay_6 = 21;
int pin_relay_7 = 22;
int pin_relay_8 = 23;
int pin_relay_9 = 25;
int pin_relay_10 = 26;
int pin_relay_11 = 27;
int pin_relay_12 = 32;
int pin_relay_13 = 33;
int pin_relay_14 = 15;
int pin_relay_15 = 5;
int pin_relay_main = 4;

int pins[15] = {pin_relay_1, pin_relay_2, pin_relay_3, pin_relay_4, pin_relay_5, pin_relay_6, pin_relay_7, pin_relay_8, pin_relay_9, pin_relay_10, pin_relay_11, pin_relay_12, pin_relay_13, pin_relay_14, pin_relay_15};

int pulse_time = 300; //the time the relay is pulsed in ms
int switch_time = 30 ; // the time it takes for the relay to switch

WebServer server(80);

Preferences preferences;

void handleRoot() {
  server.send(200, "text/html", Page);
}

String key(int relay) {
  return "r_" + String(relay);
}

void handleToggle() {
  int relay = server.arg("relay").toInt();
  if (relay >= 1 && relay <= 15) { 
    digitalWrite(pins[relay - 1], !digitalRead(pins[relay - 1]));
    preferences.putBool(key(relay - 1).c_str(), digitalRead(pins[relay - 1]) == LOW);
  }
  if (relay == 0) {
    delay(switch_time); 
    digitalWrite(pin_relay_main, LOW);
    delay(pulse_time);
    digitalWrite(pin_relay_main, HIGH);
  }
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);

  preferences.begin("click-clack", false);

  LittleFS.begin();
  

  WiFi.softAP(ssid, password);
  Serial.print("Starting Wifi");

  Serial.print("IP address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/toggle", handleToggle);
  server.begin();
  server.serveStatic("/gleisplan.png", LittleFS, "/gleisplan.png");

  for (int i = 0; i < 15; i++) {
    bool state = preferences.getBool(key(i).c_str(), false);
    pinMode(pins[i], OUTPUT);
    if (state == true) {
      digitalWrite(pins[i], LOW);
    }
    else {
      digitalWrite(pins[i], HIGH);
    }
  }
  pinMode(pin_relay_main, OUTPUT);
  digitalWrite(pin_relay_main, HIGH);
}

void loop() {
  server.handleClient();
}

