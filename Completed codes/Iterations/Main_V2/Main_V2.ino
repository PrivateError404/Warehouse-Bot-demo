#include <AccelStepper.h>
#include <Wire.h>
#include "Adafruit_TCS34725.h"

//Defining motor interface type.
#define motorInteRfaceType AccelStepper::DRIVER

//Definigng step and direction pins.
const int dirPinLF = A8;
const int stepPinLF = A9;
const int dirPinLB = A10;
const int stepPinLB = A11;
const int dirPinRB = 2;
const int stepPinRB = 3;
const int dirPinRF = 4;
const int stepPinRF = 5;
const int dirPinVT = 6;
const int stepPinVT = 7;
//Defining the ultrasonic sensor pins.
const int trigPin = 8;
const int echoPin = 9;
const int powerPin = 13; //Provides power to ultrasonic sensor

//Creating the variables.
int stepIndex = 0;
char color;
int Index = 0;
long duration;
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
  //Setting the pins
  pinMode(powerPin, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  //Setting the color sensor.
  if(tcs.begin()) {
    Serial.println("TCS34725 detected");
  } else {
    Serial.println("Not detected");
    while(1);
  }
  //Providing power to the ultrasonic sensor
  digitalWrite(powerPin, HIGH);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------
//Creating custom functions for stepper motor translation(cm to steps) and movement.

void Mforward(int distance) {
  //Translating from cm to stepper steps
  motorLF.move(distance/0.002796875);
  motorLB.move(distance/0.002796875);
  motorRB.move(-(distance/0.002796875));
  motorRF.move(-(distance/0.002796875));
}

void Mbackward(int distance) {
  //Translating from cm to stepper steps
  motorLF.move(-(distance/0.002796875));
  motorLB.move(-(distance/0.002796875));
  motorRB.move(distance/0.002796875);
  motorRF.move(distance/0.002796875);
}

void Mright(int distance) {
  //Translating from cm to stepper steps
  motorLF.move(-(distance/0.002796875));
  motorLB.move(distance/0.002796875);
  motorRB.move(distance/0.002796875);
  motorRF.move(-(distance/0.002796875));
}

void Mleft(int distance) {
  //Translating from cm to stepper steps
  motorLF.move(distance/0.002796875);
  motorLB.move(-(distance/0.002796875));
  motorRB.move(-(distance/0.002796875));
  motorRF.move(distance/0.002796875);
}

void MTright(int distance) {
  //Translating from cm to stepper steps
  motorLF.move(distance/0.002796875);
  motorLB.move(distance/0.002796875);
  motorRB.move(distance/0.002796875);
  motorRF.move(distance/0.002796875);
}

void MTleft(int distance) {
  //Translating from cm to stepper steps
  motorLF.move(-(distance/0.002796875));
  motorLB.move(-(distance/0.002796875));
  motorRB.move(-(distance/0.002796875));
  motorRF.move(-(distance/0.002796875));
}

void MDFR(int distance) {
  //Translating from cm to stepper steps
  motorLF.move(0);
  motorLB.move(distance/0.002796875);
  motorRB.move(0);
  motorRF.move(-(distance/0.002796875));
}

void MDFL(int distance) {
  //Translating from cm to stepper steps
  motorLF.move(distance/0.002796875);
  motorLB.move(0);
  motorRB.move(-(distance/0.002796875));
  motorRF.move(0);
}

void MDBR(int distance) {
  //Translating from cm to stepper steps
  motorLF.move(-(distance/0.002796875));
  motorLB.move(0);
  motorRB.move(distance/0.002796875);
  motorRF.move(0);
}

void MDBL(int distance) {
  //Translating from cm to stepper steps
  motorLF.move(0);
  motorLB.move(-(distance/0.002796875));
  motorRB.move(0);
  motorRF.move(distance/0.002796875);
}

void Mup(int distance) {
  //Translating from cm to stepper steps
  motorVT.move(distance*6400);
}

void Mdown(int distance) {
  //Translating from cm to stepper steps
  motorVT.move(-(distance*6400));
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

void colorCheck() {
  uint16_t r, g, b, c;
  tcs.getRawData(&r, &g, &b, &c);
  if (r > g && r > b) {
    Serial.println("Detected Color: RED");
    color = 'R';
  } else if (b > r && b > g && c > 50000) {
    Serial.println("Detected Color: BLUE");
    color = 'B';
  } else if (g > r && g < b && c < 50000 ) {
    Serial.println("Detected Color: GREEN");
    color = 'G';
  } else {
    Serial.println("Detected Color: UNKNOWN");
    color = 'U';
  }
}

void pickUp(){
  RUN();
  RUNT();
  if(allMotorsStopped()) {
    delay(500);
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
        Mdown(2);
        Index++;
        break;
      case 4:
        colorCheck();
        Index = 0;
        break;
      default:
        break;
    }
  }
}

void dropOff() {
  RUN();
  RUNT();
  if(allMotorsStopped()) {
    delay(500);
    switch(Index) {
      case 0:
        Mup(2);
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
        break;
      default:
        Index = 0;
        break;
    }
  }
}

void check() {
  //For checking for object
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;
  delay(200);

  Serial.println(distance);

  if(distance < 11) {
    color = 'C';
  } else {
    color = 'N';
  }
}

void Green() {
  RUN();
  RUNT();
  switch(stepIndex) {
    case 0:
      Mbackward(30);
      stepIndex++;
      break;
    case 1:
      MTright(38);
      stepIndex++;
      break;
    case 2:
      Mforward(30);
      stepIndex++;
      break;
    case 3:
      dropOff();
      if(Index == 4) {stepIndex++;}
      break;
    case 4:
      Mbackward(30);
      stepIndex++;
      break;
    case 5:
      MTleft(38);
      stepIndex++;
      break;
    case 6:
      Mforward(30);
      stepIndex++;
      color = 'U';
      break;
    default:
      stepIndex = 0;
      break;
  }
}

void Blue() {
  RUN();
  RUNT();
  switch(stepIndex) {
    case 0:
      Mbackward(30);
      stepIndex++;
      break;
    case 1:
      MTleft(38);
      stepIndex++;
      break;
    case 2:
      Mforward(30);
      stepIndex++;
      break;
    case 3:
      dropOff();
      if(Index == 4) {stepIndex++;}
      break;
    case 4:
      Mbackward(30);
      stepIndex++;
      break;
    case 5:
      MTright(38);
      stepIndex++;
      break;
    case 6:
      Mforward(30);
      stepIndex++;
      color = 'U';
      break;
    default:
      stepIndex = 0;
      break;
  }
}
void Red() {
  RUN();
  RUNT();
  switch(stepIndex) {
    case 0:
      Mbackward(30);
      stepIndex++;
      break;
    case 1:
      MTright(76);
      stepIndex++;
      break;
    case 2:
      Mforward(30);
      stepIndex++;
      break;
    case 3:
      dropOff();
      if(Index == 4) {stepIndex++;}
      break;
    case 4:
      Mbackward(30);
      stepIndex++;
      break;
    case 5:
      MTleft(76);
      stepIndex++;
      break;
    case 6:
      Mforward(30);
      stepIndex++;
      color = 'U';
      break;
    default:
      stepIndex = 0;
      break;
  }
}
//---------------------------------------------------------------------------------------------------------------------------------------

void loop() {
  RUN();
  RUNT();
  check();
  if(allMotorsStopped()) {
    delay(500);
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
      case 'C':
        pickUp();
        break;
      default:
        break;
    }
  }
}