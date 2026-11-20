#include <Arduino.h>

const uint8_t ultrasonicPin = 4;
const unsigned long sampleIntervalMs = 80;
unsigned long lastDistanceSampleAt = 0;

long readUltrasonicCM(uint8_t pin);

void setup() {
  Serial.begin(9600);
}

void loop() {
  if (millis() - lastDistanceSampleAt >= sampleIntervalMs) {
    const long distance = readUltrasonicCM(ultrasonicPin);
    Serial.print(F("D,"));
    Serial.println(distance);
    lastDistanceSampleAt = millis();
  }
}

long readUltrasonicCM(uint8_t pin) {
  pinMode(pin, OUTPUT);
  digitalWrite(pin, LOW);
  delayMicroseconds(2);
  digitalWrite(pin, HIGH);
  delayMicroseconds(10);
  digitalWrite(pin, LOW);

  pinMode(pin, INPUT);
  const unsigned long duration = pulseIn(pin, HIGH, 30000);
  return duration == 0 ? -1 : static_cast<long>(duration / 29 / 2);
}
