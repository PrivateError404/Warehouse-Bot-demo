#include <AccelStepper.h>

//Defining motor inteRBace type
#define motorInteRfaceType AccelStepper::DRIVER

//Definigng step and direction pins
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

String stepIndex;

//Create motor objects
AccelStepper motorLF(motorInteRfaceType, stepPinLF, dirPinLF);
AccelStepper motorLB(motorInteRfaceType, stepPinLB, dirPinLB);
AccelStepper motorRB(motorInteRfaceType, stepPinRB, dirPinRB);
AccelStepper motorRF(motorInteRfaceType, stepPinRF, dirPinRF);
AccelStepper motorVT(motorInteRfaceType, stepPinVT, dirPinVT);

//Checking if all motors are stopped
bool allMotorsStopped() {
  return motorLF.distanceToGo() == 0 &&
  motorLB.distanceToGo() == 0 &&
  motorRB.distanceToGo() == 0 &&
  motorRF.distanceToGo() == 0;
}

void setup() {
  //Setting the max speed and acceleration for motors
  motorLF.setMaxSpeed(1000);
  motorLF.setAcceleration(1000);
  motorLB.setMaxSpeed(1000);
  motorLB.setAcceleration(1000);
  motorRB.setMaxSpeed(1000);
  motorRB.setAcceleration(1000);
  motorRF.setMaxSpeed(1000);
  motorRF.setAcceleration(1000);
  motorVT.setMaxSpeed(1000);
  motorVT.setAcceleration(1000);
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

void Mleft(int distance) {
  //Translating from cm to stepper steps
  motorLF.move(-(distance/0.002796875));
  motorLB.move(distance/0.002796875);
  motorRB.move(distance/0.002796875);
  motorRF.move(-(distance/0.002796875));
}

void Mright(int distance) {
  //Translating from cm to stepper steps
  motorLF.move(distance/0.002796875);
  motorLB.move(-(distance/0.002796875));
  motorRB.move(-(distance/0.002796875));
  motorRF.move(distance/0.002796875);
}

void MTleft(int distance) {
  //Translating from cm to stepper steps
  motorLF.move(distance/0.002796875);
  motorLB.move(distance/0.002796875);
  motorRB.move(distance/0.002796875);
  motorRF.move(distance/0.002796875);
}

void MTright(int distance) {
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
  motorVT.move(distance/0.002796875);
}

void Mdown(int distance) {
  //Translating from cm to stepper steps
  motorVT.move(-(distance/0.002796875));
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

//---------------------------------------------------------------------------------------------------------------------------------------------------------

void pickUp(){
  RUN();
  RUNT();
  Mforward(10);
  Mup(5);
  Mbackward(10);
}

void transport() {
  RUN();
  Mright(20);
  MTright(28.76);
}

void dropOff() {
  RUN();
  RUNT();
  Mforward(10);
  Mdown(5);
  Mbackward(10);
}

void comeBack() {
  MTleft(28.76);
  Mleft(20);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------

char color = 'G';

void loop() {
  if(allMotorsStopped()) {
    delay(500);
    pickUp();
    transport();

    switch(color) {
      case 'G':
        Mright(30);
        dropOff();
        Mleft(30);
        comeBack();
        break;
      case 'R':
        Mright(20);
        dropOff();
        Mleft(20);
        comeBack();
        break;
      case 'B':
        Mright(10);
        dropOff();
        Mleft(10);
        comeBack();
        break;
    }
  }
}