int const dry_value = 4095;
int const wet_value = 1610;
int const sensor_pin = 34;
int const power_pin = 25;
int const sample = 10;

void setup() {
  Serial.begin(115200);
  pinMode(power_pin, OUTPUT);
}

void loop() {
  int average_raw = readSoilRaw();
  int average_percentage = readSoilPercent(average_raw);
  Serial.printf("Average raw: %d | Average Percentage: %d%%\n", average_raw, average_percentage);
  delay(5000);
}

int average(int pin, int samples){
  long sum = 0;
  for(int i = 0; i<samples; i++){
    sum = sum + analogRead(pin);
  }
  int result = sum/samples;
  return result;
}

int readSoilRaw(){
  digitalWrite(power_pin, HIGH);
  delay(200);

  int average_raw = average(sensor_pin, sample);
  digitalWrite(power_pin, LOW);
  return average_raw;
}

int readSoilPercent(int raw){
  int percentage = constrain(map(raw, dry_value, wet_value, 0, 100), 0, 100);
  return percentage;
}