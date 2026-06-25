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

int stepIndex = 0;

void loop() {
  RUN();

  if(allMotorsStopped()) {
    delay(500);

    switch(stepIndex) {
      case 0:
        Mforward(25);
        break;
      case 1:
        Mbackward(25);
        break;
      case 2:
        Mright(25);
        break;
      case 3:
        Mleft(25);
        break;
      case 4:
        MTright(25);
        break;
      case 5:
        MTleft(25);
        break;
      case 6:
        MDFR(25);
        break;
      case 7:
        MDFL(25);
        break;
      case 8:
        MDBR(25);
        break;
      case 9:
        MDBL(25);
        break;
      default:
      stepIndex = 0;
      return;
    }
    stepIndex++;
  }
}