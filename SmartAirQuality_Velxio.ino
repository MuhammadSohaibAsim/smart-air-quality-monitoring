#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

const int gasPin = 34;
const int greenLed = 2;
const int yellowLed = 27;
const int redLed = 14;
const int relayPin = 26;
const int buzzerPin = 25;

unsigned long lastRead = 0;

void setup() {
  Serial.begin(115200);
  dht.begin();
  pinMode(greenLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  pinMode(relayPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(relayPin, HIGH);
  Serial.println("Smart Air Quality Monitoring and Alert System");
  Serial.println("Muhammad Sohaib Asim (278) - Abdul Moez Kashif (276)");
}

void loop() {
  if (millis() - lastRead >= 2000) {
    lastRead = millis();

    int gasValue = analogRead(gasPin);
    float temp = dht.readTemperature();
    float hum = dht.readHumidity();
    String level;

    digitalWrite(greenLed, LOW);
    digitalWrite(yellowLed, LOW);
    digitalWrite(redLed, LOW);
    digitalWrite(buzzerPin, LOW);

    if (gasValue < 800) {
      level = "Good";
      digitalWrite(greenLed, HIGH);
      digitalWrite(relayPin, HIGH);
    } else if (gasValue < 1200) {
      level = "Moderate";
      digitalWrite(yellowLed, HIGH);
      digitalWrite(relayPin, HIGH);
    } else if (gasValue < 1800) {
      level = "Poor";
      digitalWrite(redLed, HIGH);
      digitalWrite(relayPin, LOW);
    } else {
      level = "Hazardous";
      digitalWrite(redLed, HIGH);
      digitalWrite(relayPin, LOW);
      digitalWrite(buzzerPin, HIGH);
    }

    Serial.print("Gas Value: ");
    Serial.print(gasValue);
    Serial.print(" | Temperature: ");
    Serial.print(temp);
    Serial.print(" C | Humidity: ");
    Serial.print(hum);
    Serial.print(" % | Air Level: ");
    Serial.println(level);
  }
}
