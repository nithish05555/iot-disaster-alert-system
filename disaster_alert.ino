/*
  IoT-Based Smart Disaster Alert System for Smart Cities
  Real-time flood and fire detection using Arduino UNO + ESP8266,
  with alerts pushed via the Blynk IoT platform.
  Author: Nithish K
*/

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

char auth[] = "YOUR_BLYNK_AUTH_TOKEN";
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

#define WATER_SENSOR_PIN A0
#define GAS_SENSOR_PIN D5
#define BUZZER_PIN D6

int waterThreshold = 500;   // adjust after calibration
int gasThreshold = 1;       // digital gas sensor: 1 = detected

BlynkTimer timer;

void checkSensors() {
  int waterLevel = analogRead(WATER_SENSOR_PIN);
  int gasDetected = digitalRead(GAS_SENSOR_PIN);

  Serial.print("Water Level: ");
  Serial.print(waterLevel);
  Serial.print(" | Gas/Fire: ");
  Serial.println(gasDetected);

  if (waterLevel > waterThreshold) {
    digitalWrite(BUZZER_PIN, HIGH);
    Blynk.logEvent("flood_alert", "Flood risk detected! Water level high.");
    Blynk.virtualWrite(V0, waterLevel);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  if (gasDetected == gasThreshold) {
    digitalWrite(BUZZER_PIN, HIGH);
    Blynk.logEvent("fire_alert", "Fire/gas leak detected!");
    Blynk.virtualWrite(V1, gasDetected);
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GAS_SENSOR_PIN, INPUT);

  Blynk.begin(auth, ssid, pass);
  timer.setInterval(2000L, checkSensors); // check every 2 seconds
}

void loop() {
  Blynk.run();
  timer.run();
}
