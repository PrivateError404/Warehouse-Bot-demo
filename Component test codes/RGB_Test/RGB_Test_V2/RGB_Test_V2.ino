#define BLUE 3
#define GREEN 4
#define RED 5

int color = 0;
const unsigned long interval = 100;
unsigned long previousMillis = 0;

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BLUE, OUTPUT);
}

void loop() {
  unsigned long currentMillis = millis();
 if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
      switch(color) {
    case 0:
     analogWrite(RED, 255);
     analogWrite(GREEN, 0);
     analogWrite(BLUE, 0);
     color++;
     break;
    case 1:
     analogWrite(RED, 255);
     analogWrite(GREEN, 150);
     analogWrite(BLUE, 0);
     color++;
     break;
    case 2:
     analogWrite(RED, 255);
     analogWrite(GREEN, 255);
     analogWrite(BLUE, 255);
     color = 0;
     break;
    }
  }
}


