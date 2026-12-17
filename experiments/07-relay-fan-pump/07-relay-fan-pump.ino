const int RELAY_PIN = 26;
const int btn = 17;
const int RELAY_ON = LOW;     
const int RELAY_OFF = HIGH;

int lastState = HIGH;         
bool fanOn = false;          

void setup() {
  Serial.begin(115200);
  digitalWrite(RELAY_PIN, RELAY_OFF);  
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(btn, INPUT_PULLUP);
}

void loop() {
  int currentState = digitalRead(btn);

  if (currentState != lastState) {         
    if (currentState == LOW) {             
      fanOn = !fanOn;                      
      if (fanOn) {
        digitalWrite(RELAY_PIN, RELAY_ON);
        Serial.println("Pump ON");
      } else {
        digitalWrite(RELAY_PIN, RELAY_OFF);
        Serial.println("Pump OFF");
      }
    }
    delay(50);                            
    currentState = digitalRead(btn);       
  }

  lastState = currentState;
}