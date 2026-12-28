#define BLYNK_TEMPLATE_ID "TMPLxxxxxx"
#define BLYNK_TEMPLATE_NAME "Smart Air Quality"
#define BLYNK_AUTH_TOKEN "YourAuthToken"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT11

char ssid[] = "YourWiFiName";
char pass[] = "YourWiFiPassword";

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

const int gasPin = 34;
const int greenLed = 2;
const int yellowLed = 27;
const int redLed = 14;
const int relayPin = 26;
const int buzzerPin = 25;

bool autoMode = true;
bool manualFan = false;
bool alertSent = false;

BLYNK_WRITE(V3) {
  manualFan = param.asInt();
  if (!autoMode) {
    digitalWrite(relayPin, manualFan ? LOW : HIGH);
  }
}

BLYNK_WRITE(V4) {
  autoMode = param.asInt();
}

void sendSensorData() {
  int gasValue = analogRead(gasPin);
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  String level;

  digitalWrite(greenLed, LOW);
  digitalWrite(yellowLed, LOW);
  digitalWrite(redLed, LOW);
  digitalWrite(buzzerPin, LOW);

  bool fanNeeded = false;

  if (gasValue < 800) {
    level = "Good";
    digitalWrite(greenLed, HIGH);
    alertSent = false;
  } else if (gasValue < 1200) {
    level = "Moderate";
    digitalWrite(yellowLed, HIGH);
    alertSent = false;
  } else if (gasValue < 1800) {
    level = "Poor";
    digitalWrite(redLed, HIGH);
    fanNeeded = true;
    alertSent = false;
  } else {
    level = "Hazardous";
    digitalWrite(redLed, HIGH);
    digitalWrite(buzzerPin, HIGH);
    fanNeeded = true;
    if (!alertSent) {
      Blynk.logEvent("hazardous_air", "Hazardous air quality detected!");
      alertSent = true;
    }
  }

  if (autoMode) {
    digitalWrite(relayPin, fanNeeded ? LOW : HIGH);
  }

  Blynk.virtualWrite(V0, temp);
  Blynk.virtualWrite(V1, hum);
  Blynk.virtualWrite(V2, gasValue);

  Serial.print("Gas Value: ");
  Serial.print(gasValue);
  Serial.print(" | Temperature: ");
  Serial.print(temp);
  Serial.print(" C | Humidity: ");
  Serial.print(hum);
  Serial.print(" % | Air Level: ");
  Serial.println(level);
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  pinMode(greenLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  pinMode(relayPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(relayPin, HIGH);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  timer.setInterval(2000L, sendSensorData);
  Serial.println("Smart Air Quality Monitoring and Alert System");
}

void loop() {
  Blynk.run();
  timer.run();
}
