#include <Servo.h>

// Pin lampu
const int lampPins[] = {2, 5, 4};
const int lampCount = 3;

// Pin servo
Servo myservo;
const int servoPin = 9;
bool servoTerbuka = false;

// Pin buzzer
const int buzzerPin = 10;
bool buzzerOn = false;

void lampsOn() {
  for (int i = 0; i < lampCount; i++) digitalWrite(lampPins[i], HIGH);
}

void lampsOff() {
  for (int i = 0; i < lampCount; i++) digitalWrite(lampPins[i], LOW);
}

void servoGerakKe180() {
  for (int pos = 0; pos <= 180; pos++) { myservo.write(pos); delay(5); }
  servoTerbuka = true;
}

void servoGerakKe0() {
  for (int pos = 180; pos >= 0; pos--) { myservo.write(pos); delay(5); }
  servoTerbuka = false;
}

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < lampCount; i++) {
    pinMode(lampPins[i], OUTPUT);
    digitalWrite(lampPins[i], LOW);
  }
  myservo.attach(servoPin);
  myservo.write(0);

  pinMode(buzzerPin, OUTPUT);
  noTone(buzzerPin);
}

void loop() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    switch (cmd) {
      case 'L': lampsOn();         break; // Lampu ON
      case 'M': lampsOff();        break; // Lampu OFF
      case 'O':                           // Servo buka
        if (!servoTerbuka) servoGerakKe180();
        break;
      case 'C':                           // Servo tutup
        if (servoTerbuka) servoGerakKe0();
        break;
      case 'B':                           // Buzzer ON (pasif - tone 1000 Hz)
        tone(buzzerPin, 1000);
        buzzerOn = true;
        break;
      case 'X':                           // Buzzer OFF
        noTone(buzzerPin);
        buzzerOn = false;
        break;
    }
  }
}
