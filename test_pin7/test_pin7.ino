// Test semua pin lampu satu per satu
// Pin akan berkedip bergantian: 2, 7, 4
// Jika salah satu tidak berkedip = pin rusak

void setup() {
  Serial.begin(9600);
  pinMode(2, OUTPUT);
  pinMode(7, OUTPUT);
  pinMode(4, OUTPUT);
}

void loop() {
  // Test pin 2
  Serial.println("PIN 2 ON");
  digitalWrite(2, HIGH); delay(1000);
  digitalWrite(2, LOW);  delay(500);

  // Test pin 7
  Serial.println("PIN 7 ON");
  digitalWrite(7, HIGH); delay(1000);
  digitalWrite(7, LOW);  delay(500);

  // Test pin 4
  Serial.println("PIN 4 ON");
  digitalWrite(4, HIGH); delay(1000);
  digitalWrite(4, LOW);  delay(500);
}
