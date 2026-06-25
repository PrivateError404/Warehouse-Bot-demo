#include <AccelStepper.h>
#include <Wire.h>
#include "Adafruit_TCS34725.h"

//Defining motor interface type.cccc
#define motorInteRfaceType AccelStepper::DRIVER

//Definigng step and direction pins.
const int dirPinLF = A8;
const int stepPinLF = A9;
const int dirPinLB = A10;
const int stepPinLB = A11;
const int dirPinRB =  14;
const int stepPinRB = 15;
const int dirPinRF = 16;
const int stepPinRF = 17;
const int dirPinVT = 18;
const int stepPinVT = 19;
//RGB led pins
const int RED1 = 2;
const int GREEN1 = 3;
const int BLUE1 = 4;
const int RED2 = 5;
const int GREEN2 = 6;
const int BLUE2 = 7;
const int RED3 = 8;
const int GREEN3 = 9;
const int BLUE3 = 10;
//Ultrasonic sensor pins
const int trigPin = A0;
const int echoPin = A1;
//Beeper pins
const int beepPin = 11;
//Creating the variables.
int stepIndex = 0;
int Index = 0;
int mode = 0;
int intervalS = 100;
int interval = 500;
unsigned long previousMillisR = 0;
unsigned long previousMillisL = 0;
unsigned long lastAction = 0;
unsigned long lastActionP = 0;
unsigned long lastActionD = 0;
const int stepConverter = 0.00559375;
bool sirenLactiVe = false;
bool sirenRactiVe = false;
bool FirstTime = true;
char color = 'N';
unsigned long currentMillis;
long duration;
int Udist;
int distance;

//Create motor objects
AccelStepper motorLF(motorInteRfaceType, stepPinLF, dirPinLF);
AccelStepper motorLB(motorInteRfaceType, stepPinLB, dirPinLB);
AccelStepper motorRB(motorInteRfaceType, stepPinRB, dirPinRB);
AccelStepper motorRF(motorInteRfaceType, stepPinRF, dirPinRF);
AccelStepper motorVT(motorInteRfaceType, stepPinVT, dirPinVT);

//Creating sensor object
Adafruit_TCS34725 tcs = Adafruit_TCS34725(
  TCS34725_INTEGRATIONTIME_154MS, 
  TCS34725_GAIN_4X
);

//Checking if all motors are stopped
bool allMotorsStopped() {
  return motorLF.distanceToGo() == 0 &&
  motorLB.distanceToGo() == 0 &&
  motorRB.distanceToGo() == 0 &&
  motorRF.distanceToGo() == 0 &&
  motorVT.distanceToGo() == 0;
}

void setup() {
  Serial.begin(9600);
  //Setting the max speed and acceleration for motors
  motorLF.setMaxSpeed(2500);
  motorLF.setAcceleration(2500);
  motorLB.setMaxSpeed(2500);
  motorLB.setAcceleration(2500);
  motorRB.setMaxSpeed(2500);
  motorRB.setAcceleration(2500);
  motorRF.setMaxSpeed(2500);
  motorRF.setAcceleration(2500);
  motorVT.setMaxSpeed(2500);
  motorVT.setAcceleration(2500);
  //Setting the pins of the RGBs
  pinMode(RED1, OUTPUT);
  pinMode(GREEN1, OUTPUT);
  pinMode(BLUE1, OUTPUT);
  pinMode(RED2, OUTPUT);
  pinMode(GREEN2, OUTPUT);
  pinMode(BLUE2, OUTPUT);
  pinMode(RED3, OUTPUT);
  pinMode(GREEN3, OUTPUT);
  pinMode(BLUE3, OUTPUT);

  //Setting the mode of the beeper
  pinMode(beepPin, OUTPUT);

  //Setting the color sensor.
  if(tcs.begin()) {
    Serial.println("TCS34725 detected");
  } else {
    Serial.println("Not detected");
    while(1);
  }

  //Setting the ultrasonic sensors
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  //
  tone
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------

void sirenR() {
  //Switch on the colors or the side RGB when turning right.
  if (currentMillis - previousMillisL >= intervalS) {
    previousMillisL = currentMillis;
    switch(mode) {
      case 0:
        analogWrite(RED2, 255);
        analogWrite(GREEN2, 0);
        analogWrite(BLUE2, 0);
        tone(beepPin, 440);
        mode++;
        break;
      case 1:
        analogWrite(RED2, 255);
        analogWrite(GREEN2, 150);
        analogWrite(BLUE2, 0);
        tone(beepPin, 880);
        mode++;
        break;
      case 2:
        analogWrite(RED2, 255);
        analogWrite(GREEN2, 255);
        analogWrite(BLUE2, 255);
        tone(beepPin, 440);
        mode = 0;
        break;
    }
  }
}

void sirenR0() {
  //Switch off the colors or the side RGB when turning left.
  analogWrite(RED2, 0);
  analogWrite(GREEN2, 0);
  analogWrite(BLUE2, 0);
  if(sirenRactiVe == false && sirenLactiVe == false) {noTone(beepPin);}
}

void sirenL() {
  //Switch on the colors or the side RGB when turning left.
  if (currentMillis - previousMillisR >= intervalS) {
    previousMillisR = currentMillis;
    switch(mode) {
      case 0:
        analogWrite(RED3, 255);
        analogWrite(GREEN3, 0);
        analogWrite(BLUE3, 0);
        tone(beepPin, 440);
        mode++;
        break;
      case 1:
        analogWrite(RED3, 255);
        analogWrite(GREEN3, 150);
        analogWrite(BLUE3, 0);
        tone(beepPin, 880);
        mode++;
        break;
      case 2:
        analogWrite(RED3, 255);
        analogWrite(GREEN3, 255);
        analogWrite(BLUE3, 255);
        tone(beepPin, 440);
        mode = 0;
      break;
    }
  }
}

void sirenL0() {
  //Switch off the colors or the side RGB when turning right.
  analogWrite(RED3, 0);
  analogWrite(GREEN3, 0);
  analogWrite(BLUE3, 0);
  if(sirenRactiVe == false && sirenLactiVe == false) {noTone(beepPin);}
}

//Creating custom functions for stepper motor translation(cm to steps) and movement.
void Mforward(int distance) {
  //Translating from cm to stepper steps
  motorLF.move(distance/0.00559375);
  motorLB.move(distance/0.00559375);
  motorRB.move(-(distance/0.00559375));
  motorRF.move(-(distance/0.00559375));
  sirenLactiVe = true;
  sirenRactiVe = true;
  Serial.println("Forward");
}

void Mbackward(int distance) {
  //Translating from cm to stepper steps
  motorLF.move(-(distance/0.00559375));
  motorLB.move(-(distance/0.00559375));
  motorRB.move(distance/0.00559375);
  motorRF.move(distance/0.00559375);
  sirenLactiVe = true;
  sirenRactiVe = true;
  Serial.println("Backward");
}

void MTright(int distance) {
  //Translating from cm to stepper steps
  motorLF.move(distance/0.00559375);
  motorLB.move(distance/0.00559375);
  motorRB.move(distance/0.00559375);
  motorRF.move(distance/0.00559375);
  sirenLactiVe = false;
  sirenRactiVe = true;
  Serial.println("right");
}

void MTleft(int distance) {
  //Translating from cm to stepper steps
  motorLF.move(-(distance/0.00559375));
  motorLB.move(-(distance/0.00559375));
  motorRB.move(-(distance/0.00559375));
  motorRF.move(-(distance/0.00559375));
  sirenLactiVe = true;
  sirenRactiVe = false;
  Serial.println("left");
}

void Mup(int distance) {
  //Translating from cm to stepper steps
  motorVT.move(distance*3200);
  sirenLactiVe = false;
  sirenRactiVe = false;
  Serial.println("up");
}

void Mdown(int distance) {
  //Translating from cm to stepper steps
  motorVT.move(-(distance*3200));
  sirenLactiVe = false;
  sirenRactiVe = false;
  Serial.println("down");
}

void RUN() {
  //Running all wheels
  motorLF.run();
  motorLB.run();
  motorRB.run();
  motorRF.run();
}

void RUNT() {
  //Running the lift
  motorVT.run();
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------

//Checking for objects in front of it
void Check() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  Udist = duration * 0.034 / 2;
  Serial.print("Distance: ");
  Serial.println(Udist);

  if(Udist <= 30) {
    Serial.println("Object");
    color = 'U';
  } else {
    Serial.println("No object");
    color = 'N';
  }
  delay(200);
}

//Checking the color of the pallet
void colorCheck() {
  uint16_t r, g, b, c;
  tcs.getRawData(&r, &g, &b, &c);
  if (r > g && r > b) {
    analogWrite(RED1, 255);
    analogWrite(GREEN1, 0);
    analogWrite(BLUE1, 0);
    Serial.println("R");
    color = 'R';
  } else if (b > r && b > g && c > 50000) {
    analogWrite(RED1, 0);
    analogWrite(GREEN1, 0);
    analogWrite(BLUE1, 255);
    Serial.println("B");
    color = 'B';
  } else if (g > r && g < b && c < 50000 ) {
    analogWrite(RED1, 0);
    analogWrite(GREEN1, 255);
    analogWrite(BLUE1, 0);
    Serial.println("G");
    color = 'G';
  } else {
    analogWrite(RED1, 0);
    analogWrite(GREEN1, 0);
    analogWrite(BLUE1, 0);
    Serial.println("N");
    color = 'N';
    sirenLactiVe = false;
    sirenRactiVe = false;
  }
}

//The pickup sequence
void pickUp() {
  RUN();
  RUNT();
  FirstTime = false;
  if (currentMillis - lastActionP >= interval) {
    lastActionP = currentMillis;
      switch(Index) {
        case 0:
          Mforward(20);
          Index++;
          break;
        case 1:
          Mup(2);
          Index++;
          break;
        case 2:
          Mbackward(20);
          Index++;
          break;
        case 3:
          colorCheck();
          if(color == 'N') {
            Mdown(2);
            Index = 0;
          } else {Index = 0;}
          break;
        default:
          break;
    }
  }
}
//The dropoff seqeunce
void dropOff() {
  if (currentMillis - lastActionD >= interval) {
    lastActionD = currentMillis;
    RUN();
    RUNT();
      switch(Index) {
        case 0:
          Mup(5);
          Index++;
          break;
        case 1:
          Mforward(20);
          Index++;
          break;
        case 2:
          Mdown(2);
          Index++;
          break;
        case 3:
          Mbackward(20);
          Index++;
          analogWrite(RED1, 0);
          analogWrite(GREEN1, 0);
          analogWrite(BLUE1, 0);
          break;
        case 4:
          Index++;
          break;
        default:
          break;
    }
  }
}

//Actions that will be executed when green is detected
void Green() {
  RUN();
  RUNT();
  if (currentMillis - lastAction >= interval) {
    lastAction = currentMillis;
    switch(stepIndex) {
      case 0:
        Mdown(5);
        stepIndex++;
        break;
      case 1:
        Mbackward(30);
        stepIndex++;
        break;
      case 2:
        MTright(38);
        stepIndex++;
        break;
      case 3:
        Mforward(30);
        stepIndex++;
        break;
      case 4:
        dropOff();
        if(Index == 5) {stepIndex++;}
        break;
      case 5:
        Mbackward(30);
        stepIndex++;
        break;
      case 6:
        MTleft(38);
        stepIndex++;
        break;
      case 7:
        Mforward(30);
        stepIndex++;
        break;
      default:
        sirenLactiVe = false;
        sirenRactiVe = false;
        color = 'N';
        stepIndex = 0;
        Index = 0;
        break;
    }
  }
}

//Actions that will be executed when blue is detected
void Blue() {
  RUN();
  RUNT();
  if (currentMillis - lastAction >= interval) {
    lastAction = currentMillis;
    switch(stepIndex) {
      case 0:
        Mdown(5);
        stepIndex++;
        break;
      case 1:
        Mbackward(30);
        stepIndex++;
        break;
      case 2:
        MTleft(38);
        stepIndex++;
        break;
      case 3:
        Mforward(30);
        stepIndex++;
        break;
      case 4:
        dropOff();
        if(Index == 5) {stepIndex++;}
        break;
      case 5:
        Mbackward(30);
        stepIndex++;
        break;
      case 6:
        MTright(38);
        stepIndex++;
        break;
      case 7:
        Mforward(30);
        stepIndex++;
        break;
      default:
        sirenLactiVe = false;
        sirenRactiVe = false;
        color = 'N';
        stepIndex = 0;
        Index = 0;
        break;
    }
  }
}

//Actions that will be executed when red
 is detected
void Red() {
  RUN();
  RUNT();
  if (currentMillis - lastAction >= interval) {
    lastAction = currentMillis;
    switch(stepIndex) {
      case 0:
        Mdown(5);
        stepIndex++;
        break;
      case 1:
        Mbackward(30);
        stepIndex++;
        break;
      case 2:
        MTright(76);
        stepIndex++;
        break;
      case 3:
        Mforward(30);
        stepIndex++;
        break;
      case 4:
        dropOff();
        if(Index == 5) {stepIndex++;}
        break;
      case 5:
        Mbackward(30);
        stepIndex++;
        break;
      case 6:
        MTleft(76);
        stepIndex++;
        break;
      case 7:
        Mforward(30);
        stepIndex++;
        break;
      default:
        sirenLactiVe = false;
        sirenRactiVe = false;
        color = 'N';
        stepIndex = 0;
        Index = 0;
        break;
    }
  }
}

//---------------------------------------------------------------------------------------------------------------------------------------

void loop() {
  currentMillis = millis(); //Keeps track of my time
  RUN();
  RUNT();
  if(sirenLactiVe) { sirenL();} else {sirenL0();} //Decides if the left siren turn on or off
  if(sirenRactiVe) { sirenR();} else {sirenR0();} //Decides if the right siren turn on or off
  if(allMotorsStopped()) {
    switch(color) {
      case 'G':
        Green();
        break;
      case 'R':
        Red();
        break;
      case 'B':
        Blue();
        break;
      case 'U':
        if(!FirstTime) {
          pickUp();
        } else {
          Mup(3);
          FirstTime = false;
        }
        break;
      default:
        Check();
        break;
    }
  }
}