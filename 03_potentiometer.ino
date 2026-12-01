// Practical 3: read a potentiometer (ADC, 0 to 4095)
// Potentiometer middle pin on GPIO 34
const int potPin = 34;
int potValue = 0;

void setup() {
  Serial.begin(115200);
}

void loop() {
  potValue = analogRead(potPin);
  Serial.println(potValue);
  delay(500);
}
