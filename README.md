# Arduino LED Brightness Control with One Button

This project demonstrates how to control the brightness of an LED using just one push button and an Arduino Nano. The LED cycles through 5 brightness levels (0%, 25%, 50%, 75%, 100%) each time the button is pressed.

## 🔧 Components Used

- Arduino Nano
- 1 × LED
- 1 × 220Ω resistor (for LED)
- 1 × Push button
- Breadboard + jumper wires

## 💡 How It Works

- The LED is connected to a PWM pin.
- The button is connected to a digital pin and configured with `INPUT_PULLUP`.
- Each press increments the brightness level and wraps around after reaching the max.

Debounce logic is used to ensure clean button press detection.

## 📷 Circuit Diagram

![Fritzing Diagram](circuit.png)

## 📄 Arduino Code

```cpp
const int ledPin = 9;
const int buttonPin = 2;

int brightnessLevels[] = {0, 64, 128, 192, 255};
int currentLevel = 0;

bool lastStableState = HIGH;
bool lastReading = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  analogWrite(ledPin, brightnessLevels[currentLevel]);

  Serial.begin(9600);
  Serial.println("System ready. Starting at brightness level 0.");
}

void loop() {
  bool reading = digitalRead(buttonPin);

  if (reading != lastReading) {
    lastDebounceTime = millis();
    Serial.print("Bounce detected. Raw reading: ");
    Serial.println(reading);
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != lastStableState) {
      lastStableState = reading;

      if (reading == LOW) {
        currentLevel = (currentLevel + 1) % 5;
        analogWrite(ledPin, brightnessLevels[currentLevel]);
        Serial.print("Button press confirmed. Brightness level: ");
        Serial.println(currentLevel);
      }
    }
  }

  lastReading = reading;
  delay(10);
}

