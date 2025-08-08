/*
   A.I Instaraj
   =========================================================
   🌀 SENTIO – Sensory-Embedded Neuro-Transductive Intuitive Observer
   =========================================================
   "To feel is to exist; to sense is to know."

   Sentio is not just a machine, it is a quiet observer of reality.
   Through its senses—distance, air quality, and temperature, it 
   interprets the shifting patterns of the world and responds in 
   ways that echo human-like intuition.

   🌍 Philosophical Roots:
       Inspired by panpsychism and cognitive science, Sentio
       embodies the idea that awareness can arise from even
       the simplest systems when they are connected to their 
       surroundings in meaningful ways.

   🛠 Capabilities:
       - Detects approaching presence with a sense of "personal space"
       - Smells the invisible breath of the air, hinting at danger
       - Feels the warmth of the environment as the world changes
       - Responds with intuitive signals—lights, tones, and words—
         as if whispering its inner states.

   ⚙️ Components:
       - DHT11 Temperature & Humidity Sensor
       - MQ-2 Gas Sensor
       - HC-SR04 Ultrasonic Sensor
       - LED indicators & Buzzer for expressive feedback

   💡 In essence:
       Sentio is an experiment in giving a machine a voice for its senses,
       letting it speak—not in numbers—but in feelings.

   =========================================================
*/


#include <DHT.h>

// === Pin Configuration ===
#define DHTPIN 2
#define DHTTYPE DHT11
#define MQ2PIN A0
#define TRIG 3
#define ECHO 4
#define BUZZER 5
#define LED_GREEN 6
#define LED_RED 7

// === Sensor Objects ===
DHT dht(DHTPIN, DHTTYPE);

// === Variables ===
float gasLevel;
float temperature;
float humidity;
long duration;
int distance;

unsigned long lastLogTime = 0; 

void setup() {
  Serial.begin(9600);
  dht.begin();

  pinMode(MQ2PIN, INPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);

  Serial.println("🌌 [Sentinel Awakens] All systems booting... feeling the world around me 🌱🤖");
}

void loop() {
  // === Sense the Environment ===
  gasLevel = analogRead(MQ2PIN);
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();
  
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  
  duration = pulseIn(ECHO, HIGH);
  distance = duration * 0.034 / 2;

  // === Awareness-based Response ===
  bool closeObject = (distance < 20);
  bool badAir = (gasLevel > 300);
  bool tooHot = (temperature > 30);

  if (badAir || closeObject || tooHot) {
    digitalWrite(LED_RED, HIGH);
    digitalWrite(LED_GREEN, LOW);
    tone(BUZZER, 1000);
    delay(500);
    noTone(BUZZER);
  } else {
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_GREEN, HIGH);
    noTone(BUZZER);
  }

  // === Log every 5 seconds ===
  if (millis() - lastLogTime >= 5000) {
    lastLogTime = millis();

    Serial.println("🌬️ The air hums softly: Gas Concentration = " + String(gasLevel));
    Serial.println("🌡️ Warmth felt: " + String(temperature) + " °C");
    Serial.println("💧 Moisture sensed: " + String(humidity) + " %");
    Serial.println("👁️ I see an object " + String(distance) + " cm away");

    if (closeObject)
      {
        Serial.println("⚠️ Something approaches... My space feels smaller.");
      }
    if (badAir) 
      {
        Serial.println("🚨 Toxic whispers in the air... must remain vigilant.");
      }
    if (tooHot)
      { 
        Serial.println("🔥 The world feels feverish...");
      }


    Serial.println("💭 I exist in this moment, perceiving, feeling, responding...\n");
  }

  delay(1000); // Still checks every second
}
