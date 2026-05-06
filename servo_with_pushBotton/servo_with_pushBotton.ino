// Make sure Servo library is installed in Arduino IDE
// Sketch > Include Library > Manage Libraries > Search "Servo" > Install
#include <Servo.h>

Servo myservo;
const int buttonPin = 2;
bool posisiTerbuka = false;

void gerakKe180() {
  for (int pos = 0; pos <= 180; pos++) {
    myservo.write(pos);
    delay(5);
  }
  posisiTerbuka = true;
}

void gerakKe0() {
  for (int pos = 180; pos >= 0; pos--) {
    myservo.write(pos);
    delay(5);
  }
  posisiTerbuka = false;
}

void setup() {
  Serial.begin(9600);
  myservo.attach(9);
  pinMode(buttonPin, INPUT_PULLUP);
  myservo.write(0);
}

void loop() {
  // Kontrol via Serial (dari React web)
  // 'O' = buka (180 derajat), 'C' = tutup (0 derajat)
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    if (cmd == 'O' && !posisiTerbuka) {
      gerakKe180();
    } else if (cmd == 'C' && posisiTerbuka) {
      gerakKe0();
    }
  }

  // Kontrol via tombol fisik (INPUT_PULLUP, ditekan = LOW)
  if (digitalRead(buttonPin) == LOW) {
    if (!posisiTerbuka) {
      gerakKe180();
    } else {
      gerakKe0();
    }
    while (digitalRead(buttonPin) == LOW);
    delay(50);
  }
}