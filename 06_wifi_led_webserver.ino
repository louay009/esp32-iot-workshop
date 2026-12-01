// Project 5 - ESP32 Switch Web Server
// L'Afaq Learning Academy - Session 3
// Control two LEDs (GPIO 26 and GPIO 27) from a phone browser.
// Serial Monitor: 115200 baud

#include <WiFi.h>
#include <WebServer.h>

// ---- Where is the code running? ----
// true  = Wokwi simulator (connects to the "Wokwi-GUEST" network)
// false = real board in the lab (the ESP32 creates its own Wi-Fi network)
const bool inWokwi = true;

// ---- Lab Wi-Fi network: change the group number ----
const char* apName = "Afaq-G1";      // network name (one per group)
const char* apPass = "12345678";     // password: at least 8 characters

const int led1 = 26;                 // LED 1 (through 220 ohm)
const int led2 = 27;                 // LED 2 (through 220 ohm)
bool led1On = false;
bool led2On = false;

WebServer server(80);                // port 80 = normal web page port

// Turn one LED on or off and remember its state
void setLed(int pin, bool on) {
  digitalWrite(pin, on ? HIGH : LOW);
  if (pin == led1) led1On = on;
  if (pin == led2) led2On = on;
  Serial.print("GPIO ");
  Serial.print(pin);
  Serial.println(on ? " ON" : " OFF");
}

// HTML for one LED: its state and one button
String ledBlock(String name, int pin, bool on) {
  String s = "<p>" + name + " - State: <b>" + (on ? "ON" : "OFF") + "</b></p>";
  if (on) {
    s += "<p><a href='/" + String(pin) + "/off'><button class='btn off'>OFF</button></a></p>";
  } else {
    s += "<p><a href='/" + String(pin) + "/on'><button class='btn'>ON</button></a></p>";
  }
  return s;
}

// The whole web page
String makePage() {
  String page = "<!DOCTYPE html><html><head>";
  page += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  page += "<link rel='icon' href='data:,'>";
  page += "<style>body{font-family:Arial;text-align:center}";
  page += ".btn{background:#0B7A75;color:white;border:none;padding:16px 40px;font-size:28px;border-radius:10px}";
  page += ".off{background:#555555}</style></head><body>";
  page += "<h1>ESP32 Web Server</h1>";
  page += ledBlock("LED 1 (GPIO 26)", led1, led1On);
  page += ledBlock("LED 2 (GPIO 27)", led2, led2On);
  page += "</body></html>";
  return page;
}

// Send the page, and print which address was requested
void sendPage() {
  Serial.print("Request: ");
  Serial.println(server.uri());
  server.send(200, "text/html", makePage());
}

// One function for each address (URL)
void pageHome()  { sendPage(); }
void led1OnUrl()  { setLed(led1, true);  sendPage(); }
void led1OffUrl() { setLed(led1, false); sendPage(); }
void led2OnUrl()  { setLed(led2, true);  sendPage(); }
void led2OffUrl() { setLed(led2, false); sendPage(); }

void setup() {
  Serial.begin(115200);
  delay(500);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  setLed(led1, false);
  setLed(led2, false);

  if (inWokwi) {
    // Wokwi: join the simulator's network
    Serial.print("Connecting to Wokwi-GUEST");
    WiFi.begin("YOUR_WIFI_SSID", "YOUR_WIFI_PASSWORD");
    while (WiFi.status() != WL_CONNECTED) {
      delay(500);
      Serial.print(".");
    }
    Serial.println();
    Serial.print("Connected! IP address: ");
    Serial.println(WiFi.localIP());
  } else {
    // Lab: the ESP32 becomes a Wi-Fi network (Access Point)
    WiFi.begin("YOUR_WIFI_SSID", "YOUR_WIFI_PASSWORD");
    while (WiFi.status() != WL_CONNECTED) {
      delay(500);
      Serial.print(".");
    }
    Serial.print("Wi-Fi network: ");
    Serial.println(apName);
    Serial.print("Open in the browser: http://");
    Serial.println(WiFi.softAPIP());   // usually 192.168.4.1
  }

  // Which function answers which address
  server.on("/", pageHome);
  server.on("/26/on", led1OnUrl);
  server.on("/26/off", led1OffUrl);
  server.on("/27/on", led2OnUrl);
  server.on("/27/off", led2OffUrl);
  server.begin();
  Serial.println("Web server started");
  Serial.println("Test without a phone: type 26 on / 26 off / 27 on / 27 off");
}

void loop() {
  server.handleClient();             // answer the phone's requests

  // Test from the Serial Monitor (useful in Wokwi)
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd == "26 on") setLed(led1, true);
    else if (cmd == "26 off") setLed(led1, false);
    else if (cmd == "27 on") setLed(led2, true);
    else if (cmd == "27 off") setLed(led2, false);
    else Serial.println("Commands: 26 on / 26 off / 27 on / 27 off");
  }
}
