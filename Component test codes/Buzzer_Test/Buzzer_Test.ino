int buzzerPin = 8;

void setup() {
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
 // Low beep
  tone(buzzerPin, 440); // A4
  delay(300);
  noTone(buzzerPin);
  delay(100);

  // High beep
  tone(buzzerPin, 880); // A5
  delay(300);
  noTone(buzzerPin);
  delay(100);
}