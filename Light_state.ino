const int ledPin = 9;
const int buttonPin = 2;

int brightnessLevels[] = {0, 64, 128, 192, 255};
int currentLevel = 0;

bool lastStableState = HIGH;      // last stable state of button
bool lastReading = HIGH;          // last actual reading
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

  delay(10);  // keep loop responsive without spamming
}
