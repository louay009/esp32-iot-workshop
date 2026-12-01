// Practical 4: fading LED (PWM) on GPIO 5
// Works with both versions of the ESP32 add-on (2.x and 3.x).
const int ledPin = 5;
const int freq = 5000;       // 5000 Hz
const int ledChannel = 0;    // used only by add-on 2.x
const int resolution = 8;    // 8 bits: duty from 0 to 255

void pwmBegin() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(ledPin, freq, resolution);
#else
  ledcSetup(ledChannel, freq, resolution);
  ledcAttachPin(ledPin, ledChannel);
#endif
}

void pwmWrite(int duty) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(ledPin, duty);
#else
  ledcWrite(ledChannel, duty);
#endif
}

void setup() {
  pwmBegin();
}

void loop() {
  // increase the brightness
  for (int dutyCycle = 0; dutyCycle <= 255; dutyCycle++) {
    pwmWrite(dutyCycle);
    delay(15);
  }
  // decrease the brightness
  for (int dutyCycle = 255; dutyCycle >= 0; dutyCycle--) {
    pwmWrite(dutyCycle);
    delay(15);
  }
}
