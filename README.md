# ESP32 IoT Workshop

Beginner-friendly **ESP32 / Arduino** sketches I wrote for the hands-on electronics
sessions I ran at L'Afaq Learning Academy. Each one is small, commented, and builds
on the last — from blinking an LED to serving a web page that controls the board
from your phone.

All sketches target the **ESP32** using the Arduino core, and note where the API
differs between the **2.x and 3.x** versions of the ESP32 board add-on.

## Sketches

| # | Sketch | Concept | Pins |
|---|---|---|---|
| 01 | [`01_blink.ino`](01_blink.ino) | Digital output, `delay()` | Built-in LED (GPIO 2) |
| 02 | [`02_button_led.ino`](02_button_led.ino) | Digital input, reading a button | LED GPIO 5, button GPIO 4 |
| 03 | [`03_potentiometer.ino`](03_potentiometer.ino) | Analog input (ADC, 0–4095) | Pot GPIO 34 |
| 04 | [`04_pwm_fade.ino`](04_pwm_fade.ino) | PWM output, fading an LED | LED GPIO 5 |
| 05 | [`05_dimmer_challenge.ino`](05_dimmer_challenge.ino) | Challenge: pot sets LED brightness | Pot GPIO 34 → LED GPIO 5 |
| 06 | [`06_wifi_led_webserver.ino`](06_wifi_led_webserver.ino) | Wi-Fi + HTTP server, control LEDs from a browser | LEDs GPIO 26 & 27 |

## Getting started

1. Install the [Arduino IDE](https://www.arduino.cc/en/software) and add **ESP32
   board support** (Boards Manager → "esp32" by Espressif).
2. Select your ESP32 board and the right serial port.
3. Open a sketch, wire up the components as described in its header comment, and
   upload. Serial Monitor runs at **115200 baud** where used.

### Wiring notes

- Use a **220 Ω** resistor in series with any LED.
- The button in sketch 02 assumes a **10 kΩ pull-down**.
- GPIO **34** is input-only — perfect for the potentiometer (ADC).

### For the Wi-Fi sketch (06)

Set your network credentials before uploading:

```cpp
WiFi.begin("YOUR_WIFI_SSID", "YOUR_WIFI_PASSWORD");
```

The board prints its IP address to the Serial Monitor — open that IP in a browser
on the same network to toggle the LEDs.

---

<sub>Teaching material — free to use and adapt for your own workshops.</sub>
