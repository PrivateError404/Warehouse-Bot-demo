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

bool allMotorsStopped() {
  return motorLF.distanceToGo() == 0 &&
  motorLB.distanceToGo() == 0 &&
  motorRF.distanceToGo() == 0 &&
  motorRB.distanceToGo() == 0;
}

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
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------

void Mforward() {
  //Set initial speeds
  motorLF.move(1766);
  motorLB.move(1766);
  motorRF.move(-1766);
  motorRB.move(-1766);
}

void Mbackward() {
  //Set initial speeds
  motorLF.move(-1766);
  motorLB.move(-1766);
  motorRF.move(1766);
  motorRB.move(1766);
}

void Mright() {
  //Set initial speeds
  motorLF.move(-1766);
  motorLB.move(1766);
  motorRF.move(1766);
  motorRB.move(-1766);
}

void Mleft() {
  //Set initial speeds
  motorLF.move(1766);
  motorLB.move(-1766);
  motorRF.move(-1766);
  motorRB.move(1766);
}

void MTleft() {
  motorLF.move(-1766);
  motorLB.move(-1766);
  motorRF.move(1766);
  motorRB.move(1766);
}

void MTright() {
  motorLF.move(-1766);
  motorLB.move(-1766);
  motorRF.move(1766);
  motorRB.move(1766);
}

void MDFR() {
  motorLF.move(0);
  motorLB.move(1766);
  motorRF.move(1766);
  motorRB.move(0);
}

void MDFL() {
  motorLF.move(1766);
  motorLB.move(0);
  motorRF.move(0);
  motorRB.move(1766);
}

void MDBR() {
  motorLF.move(-1766);
  motorLB.move(0);
  motorRF.move(0);
  motorRB.move(-1766);
}

void MDBL() {
  motorLF.move(0);
  motorLB.move(-1766);
  motorRF.move(-1766);
  motorRB.move(0);
}

void Mup() {
  motorVT.move(1766);
}

void Mdown() {
  motorVT.move(-1766);
}

void RUN() {
  motorLF.run();
  motorLB.run();
  motorRF.run();
  motorRB.run();
}

void RUNT() {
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
        Mforward();
        break;
      case 1:
        Mbackward();
        break;
      case 2:
        Mright();
        break;
      case 3:
        Mleft();
        break;
      case 4:
        MTright();
        break;
      case 5:
        MTleft();
        break;
      case 6:
        MDFR();
        break;
      case 7:
        MDFL();
        break;
      case 8:
        MDBR();
        break;
      case 9:
        MDBL();
        break;
      default:
      stepIndex = 0;
      return;
    }
    stepIndex++;
  }
}