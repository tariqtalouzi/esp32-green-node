const int LED_PIN = 16;
unsigned long blink_timer = 0;
unsigned long print_timer = 0;
const long blink_interval = 500;
const long print_interval = 2000;
bool led_state = LOW;
void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  unsigned long current_timer = millis();

  if(current_timer - blink_timer >= blink_interval){
    led_state = !led_state;
    digitalWrite(LED_PIN, led_state);
    blink_timer = current_timer;
  }
  if(current_timer - print_timer >= print_interval){
    Serial.println("Type Shift");
    print_timer = current_timer;
  }

  
}
