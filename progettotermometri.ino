#include "DHT.h"
#define DHTTYPE DHT11
#define DHTPIN 2
#include "max6675.h"

int Vcc = 13;
int thermoDO = 10;
int thermoCS = 11;
int thermoCLK = 12;
float Vout = 0;
float R1 = 10000.00;
float R25 = 10000.00;
const float Vi = 1023.00;
float Rt;
float NTC;
const float T0 = 273.15;
const float T2 = 298.15;
const float B = 3965;
int pin = A0;
int delta = 2000;
unsigned long old_millis = 0;
unsigned long time = 0;

DHT dht(DHTPIN, DHTTYPE);
MAX6675 thermocouple(thermoCLK, thermoCS, thermoDO);


void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(Vcc, OUTPUT);
  digitalWrite(Vcc, HIGH);
  dht.begin();
  delay(500);
}

void loop() {
  unsigned long now = millis();
  if (now >= old_millis + delta) {
    //Termometro classico
    old_millis = now;
    Vout = analogRead(A0);
    Rt = (Vi / Vout - 1) * R1;
    NTC = (B / (log(Rt / R25) + (B / T2))) - T0;


    //Termometro + sensore di umidità
    float DHT11 = dht.readTemperature();
    if (isnan(DHT11)) {
      Serial.println(F("Failed to read from DHT sensor!"));
      return;
    }
    time = now / 1000;
    Serial.print(time);
    Serial.print(",");
    Serial.print(NTC);
    Serial.print(",");
    Serial.print(DHT11);
    Serial.print(",");
    Serial.println(thermocouple.readCelsius());
  }
}
