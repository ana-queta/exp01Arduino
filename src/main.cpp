
#include <Arduino.h>

const int speakerPin = 3;     // Grove Speaker connected to D3
const int ultrasonicPin = 4;  // Grove Ultrasonic Ranger connected to D4

long readUltrasonicCM(int pin);

void setup() {
  Serial.begin(9600);
  pinMode(speakerPin, OUTPUT);
}

void loop() {
  long distance = readUltrasonicCM(ultrasonicPin);

  // Print distance to Serial Monitor
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Beep when an object is closer than 20 cm
  if (distance > 0 && distance < 20) {
    tone(speakerPin, 440, 150); // Play a 440Hz beep for 150ms
    delay(250);
  } else {
    noTone(speakerPin);
    delay(150);
  }
}

// Helper function for Grove 1-pin Ultrasonic Ranger
long readUltrasonicCM(int pin) {
  pinMode(pin, OUTPUT);
  digitalWrite(pin, LOW);
  delayMicroseconds(2);
  digitalWrite(pin, HIGH);
  delayMicroseconds(10);
  digitalWrite(pin, LOW);

  pinMode(pin, INPUT);
  long duration = pulseIn(pin, HIGH, 30000); // 30ms timeout
  return duration / 29 / 2;                  // Convert time to centimeters
}