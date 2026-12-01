// Practical 1: Blink the built-in LED (GPIO 2)
const int ledPin = 2;  // built-in blue LED

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  digitalWrite(ledPin, HIGH);
  delay(1000);
  digitalWrite(ledPin, LOW);
  delay(1000);
}
