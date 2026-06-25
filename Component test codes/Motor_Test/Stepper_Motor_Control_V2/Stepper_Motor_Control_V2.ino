#include <AccelStepper.h>

//Defining motor interface type
#define motorInterfaceType AccelStepper::DRIVER

//Definigng step and direction pins
const int dirPinLF = A8;
const int stepPinLF = A9;
const int dirPinLB = A10;
const int stepPinLB = A11;
const int dirPinRF = 2;
const int stepPinRF = 3;
const int dirPinRB = 4;
const int stepPinRB = 5;
const int dirPinVT = 6;
const int stepPinVT = 7;

//Create motor objects
AccelStepper motorLF(motorInterfaceType, stepPinLF, dirPinLF);
AccelStepper motorLB(motorInterfaceType, stepPinLB, dirPinLB);
AccelStepper motorRF(motorInterfaceType, stepPinRF, dirPinRF);
AccelStepper motorRB(motorInterfaceType, stepPinRB, dirPinRB);
AccelStepper motorVT(motorInterfaceType, stepPinVT, dirPinVT);

//Timing
unsigned long phaseStartTime;
unsigned long duration = 3000;
bool isForward = true;


void setup() {
  //Setting the max speed and acceleration for motors
  motorLF.setMaxSpeed(1000);
  motorLF.setAcceleration(1000);
  motorLB.setMaxSpeed(1000);
  motorLB.setAcceleration(1000);
  motorRF.setMaxSpeed(1000);
  motorRF.setAcceleration(1000);
  motorRB.setMaxSpeed(1000);
  motorRB.setAcceleration(1000);
  motorVT.setMaxSpeed(1000);
  motorVT.setAcceleration(1000);

  //Moving motors to initial positions
  motorLF.moveTo(1000);
  motorLB.moveTo(1000);
  motorRF.moveTo(1000);
  motorRB.moveTo(1000);
  motorVT.moveTo(1000);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------

void Mforward() {
  //Set initial speeds
  motorLF.setSpeed(1000);
  motorLB.setSpeed(1000);
  motorRF.setSpeed(-1000);
  motorRB.setSpeed(-1000);
}

void Mbackward() {
  //Set initial speeds
  motorLF.setSpeed(-1000);
  motorLB.setSpeed(-1000);
  motorRF.setSpeed(1000);
  motorRB.setSpeed(1000);
}

void Mright() {
  //Set initial speeds
  motorLF.setSpeed(-1000);
  motorLB.setSpeed(1000);
  motorRF.setSpeed(1000);
  motorRB.setSpeed(-1000);
}

void Mleft() {
  //Set initial speeds
  motorLF.setSpeed(1000);
  motorLB.setSpeed(-1000);
  motorRF.setSpeed(-1000);
  motorRB.setSpeed(1000);
}

void MTleft() {
  motorLF.setSpeed(-1000);
  motorLB.setSpeed(-1000);
  motorRF.setSpeed(1000);
  motorRB.setSpeed(1000);
}

void MTright() {
  motorLF.setSpeed(-1000);
  motorLB.setSpeed(-1000);
  motorRF.setSpeed(1000);
  motorRB.setSpeed(1000);
}

void MDFR() {
  motorLF.setSpeed(0);
  motorLB.setSpeed(1000);
  motorRF.setSpeed(1000);
  motorRB.setSpeed(0);
}

void MDFL() {
  motorLF.setSpeed(1000);
  motorLB.setSpeed(0);
  motorRF.setSpeed(0);
  motorRB.setSpeed(1000);
}

void MDBR() {
  motorLF.setSpeed(-1000);
  motorLB.setSpeed(0);
  motorRF.setSpeed(0);
  motorRB.setSpeed(-1000);
}

void MDBL() {
  motorLF.setSpeed(0);
  motorLB.setSpeed(-1000);
  motorRF.setSpeed(-1000);
  motorRB.setSpeed(0);
}

void Mup() {
  motorVT.setSpeed(1000);
}

void Mdown() {
  motorVT.setSpeed(-1000);
}

void RUN() {
  motorLF.runSpeed();
  motorLB.runSpeed();
  motorRF.runSpeed();
  motorRB.runSpeed();
}

void RUNT() {
  motorVT.runSpeed()
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------

void loop() {
}