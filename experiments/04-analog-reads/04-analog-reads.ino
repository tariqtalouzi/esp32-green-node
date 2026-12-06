const int pot_pin = 32;
const int LDR_pin = 33;
unsigned long LDR_pot_timer = 0;
const long interval = 500;
void setup() {
  Serial.begin(115200);
}

void loop() {
  unsigned long current_timer = millis();

  
  if(current_timer - LDR_pot_timer >= interval){
    int raw_pot = analogRead(pot_pin);
    int raw_LDR = analogRead(LDR_pin);
    int average_pot = average(pot_pin, 10);
    int average_LDR = average(LDR_pin, 10);
    int percent_pot = readPercent(pot_pin, 10);
    int percent_LDR = readPercent(LDR_pin, 10);
    Serial.printf("raw pot = %d, average = %d, percentage = %d\n", raw_pot, average_pot, percent_pot);
    Serial.printf("raw LDR = %d, average = %d, percentage = %d\n", raw_LDR, average_LDR, percent_LDR);


    LDR_pot_timer = current_timer;

  }
  
}

int average(int pin, int samples){
  long sum = 0;
  for(int i = 0; i<samples; i++){
    sum = sum + analogRead(pin);
  }
  int result = sum/samples;
  return result;
}

int readPercent(int pin, int samples){
  int estimate = average(pin, samples);
  int percentage;
  percentage = constrain(map(estimate,0,4095,0,100),0,100);
  return percentage;
}
