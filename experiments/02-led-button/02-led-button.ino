const int LED_PIN = 16;
const int btn = 17;
int lastState = HIGH;
void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(btn, INPUT_PULLUP);
  Serial.begin(115200);
}

void loop() {
  int currentState = digitalRead(btn);

  if (currentState == LOW) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }

  if (currentState != lastState) {
    if (currentState == LOW) {
      Serial.println("Button Pressed");
    } else {
      Serial.println("Button Released");
    }
    delay(50);
  
  }

  lastState = currentState;
}