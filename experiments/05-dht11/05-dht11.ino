#include <DHT.h>
#define DHTPIN 4
#define DHTTYPE DHT11
const long interval = 2000;
unsigned long last_timer = 0;
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();

}

void loop() {
  unsigned long current_timer = millis();
  
  if(current_timer - last_timer >= interval){
    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature();
    if(isnan(humidity) || isnan(temperature)){
      Serial.println("DHT11 read failed");
    }else{
      Serial.printf("Humidity: %.1f%% | Temperature: %.1f°C\n", humidity, temperature);
    }
    last_timer = current_timer;
  }
}
