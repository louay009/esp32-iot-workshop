// Challenge: Dimmer. The potentiometer (GPIO 34) sets the LED brightness (GPIO 5).
// Works with both versions of the ESP32 add-on (2.x and 3.x).
const int potPin = 34;
const int ledPin = 5;
const int freq = 5000;
const int ledChannel = 0;    // used only by add-on 2.x
const int resolution = 8;    // duty from 0 to 255

void setup() {
  Serial.begin(115200);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(ledPin, freq, resolution);
#else
  ledcSetup(ledChannel, freq, resolution);
  ledcAttachPin(ledPin, ledChannel);
#endif
}

void loop() {
  int pot = analogRead(potPin);   // 0 to 4095
  int brightness = pot / 16;      // 0 to 255
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(ledPin, brightness);
#else
  ledcWrite(ledChannel, brightness);
#endif
  Serial.println(brightness);
  delay(50);
}
