#include <AccelStepper.h>
#include "Wire.h"
#include <MPU6050_light.h>

//Variables to keep track of beep intervals
unsigned long beepStartTime = 0;
int beepStage = 0; //Tells us which stage of the beep will be executed

//Variables of the ultrasonic sensor
long duration;
int distance;

//Variable indicating which movement should be executed.
int stepIndex = 0;

MPU6050 mpu(Wire);
unsigned long timer = 0;

//Defining motor inteRBace type.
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
//Defing the beeper pin
const int buzzerPin = 8;
//Defining the UltraSonic sensor pins
const int trigPin = 9;
const int echoPin = 8;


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
  motorRF.distanceToGo() == 0 &&
  motorVT.distanceToGo() == 0;
}

void setup() {
  //Setting the gyroscope
  Serial.begin(9600);
  Wire.begin();
  byte status = mpu.begin();
  //Stops everything if it cannot connect to the MPU6050
  while(status!=0){ 
    Beep();
    delay(1000);
  } 
  delay(1000);
  mpu.calcOffsets(); //Calculates offsets

  //Setting up the pins of the ultrasonic sensor
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);

  //Setting the max speed and acceleration for motors
  motorLF.setMaxSpeed(1000);
  motorLF.setAcceleration(1000);
  motorLB.setMaxSpeed(1000);
  motorLB.setAcceleration(1000);
  motorRB.setMaxSpeed(1000);
  motorRB.setAcceleration(1000);
  motorRF.setMaxSpeed(1000);
  motorRF.setAcceleration(1000);
  motorVT.setMaxSpeed(3500);
  motorVT.setAcceleration(3500);
  pinMode(buzzerPin, OUTPUT);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------
//Creating custom functions for stepper motor translation(cm to steps) and movement.

void Mforward(int distance) {
  //For moving forward
  motorLF.move(distance/0.002796875);
  motorLB.move(distance/0.002796875);
  motorRB.move(-(distance/0.002796875));
  motorRF.move(-(distance/0.002796875));
}

void Mbackward(int distance) {
  //For moving backward
  motorLF.move(-(distance/0.002796875));
  motorLB.move(-(distance/0.002796875));
  motorRB.move(distance/0.002796875);
  motorRF.move(distance/0.002796875);
}

void Mright(int distance) {
  //For moving sideways right
  motorLF.move(-(distance/0.002796875));
  motorLB.move(distance/0.002796875);
  motorRB.move(distance/0.002796875);
  motorRF.move(-(distance/0.002796875));
}

void Mleft(int distance) {
  //For moving sideways left
  motorLF.move(distance/0.002796875);
  motorLB.move(-(distance/0.002796875));
  motorRB.move(-(distance/0.002796875));
  motorRF.move(distance/0.002796875);
}

void MTright(int distance) {
  //For turning right
  motorLF.move(distance/0.002796875);
  motorLB.move(distance/0.002796875);
  motorRB.move(distance/0.002796875);
  motorRF.move(distance/0.002796875);
}

void MTleft(int distance) {
  //For turning left
  motorLF.move(-(distance/0.002796875));
  motorLB.move(-(distance/0.002796875));
  motorRB.move(-(distance/0.002796875));
  motorRF.move(-(distance/0.002796875));
}

void MDFR(int distance) {
  //For moving diagnaly forward right
  motorLF.move(0);
  motorLB.move(distance/0.002796875);
  motorRB.move(0);
  motorRF.move(-(distance/0.002796875));
}

void MDFL(int distance) {
  //For moving forward diagnaly left
  motorLF.move(distance/0.002796875);
  motorLB.move(0);
  motorRB.move(-(distance/0.002796875));
  motorRF.move(0);
}

void MDBR(int distance) {
  //For moving diagnaly backward right
  motorLF.move(-(distance/0.002796875));
  motorLB.move(0);
  motorRB.move(distance/0.002796875);
  motorRF.move(0);
}

void MDBL(int distance) {
  //For moving diagnaly backward left
  motorLF.move(0);
  motorLB.move(-(distance/0.002796875));
  motorRB.move(0);
  motorRF.move(distance/0.002796875);
}

void Mup(int distance) {
  //For moving the lift up
  motorVT.move(distance*6400);
}

void Mdown(int distance) {
  //For moving the lift down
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

void Beep() {
  //For continous beeping
  unsigned long currentMillis = millis();

  switch(beepStage) {
    case 0:
      tone(buzzerPin, 440);
      beepStartTime = currentMillis;
      beepStage = 1;
      break;
    case 1: 
        if (currentMillis - beepStartTime >= 300) {
        noTone(buzzerPin);
        beepStartTime = currentMillis;
        beepStage = 2;
      }
      break;
    case 2:
        if (currentMillis - beepStartTime >= 100) {
        tone(buzzerPin, 880); 
        beepStartTime = currentMillis;
        beepStage = 3;
      }
      break;
    case 3:
        if (currentMillis - beepStartTime >= 300) {
        noTone(buzzerPin);
        beepStage = 4;
      }
      break;
    default:
      beepStage = 0;
      break;
  }
}

void correctAngle() {
  //For angle correctiom
  float radius = 11.085; //Half of width of robot
  float angle = mpu.getAngleZ();
  float cmToMove = (PI * radius * angle) / 180.0;
  MTright(-cmToMove); // rotate opposite to current angle error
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

  if(distance < 11) {
    stepIndex++;
  } else {
    stepIndex = 0;
  }
}

//--------------------------------------------------------------------------------------------------------------------------------------------------------
//Using movement functions for simplifying each step of the proccess.

void pickUp(){
  RUN();
  RUNT();
  Beep();
  if(allMotorsStopped()) {
    delay(500);
    switch(stepIndex) {
      case 0:
        check();
        break;
      case 1:
        Mforward(10);
        stepIndex++;
        break;
      case 2:
        Mup(5);
        stepIndex++;
        break;
      case 3:
        Mbackward(10);
        stepIndex++;
        break;
      default:
        break;
    }
  }
}

void transport() {
  RUN();
  if(allMotorsStopped()) {
    delay(500);
    switch(stepIndex) {
      case 4:
        MTright(40);
        stepIndex++;
        break;
      case 5:
        Mforward(30);
        break;
      case 6:
        Mright(30);
        stepIndex++;
        break;
      case 7:
        correctAngle();
        stepIndex++;
      default:
        break;
    }
  }
}

void dropOff() {
  RUN();
  RUNT();
  Beep();
  if(allMotorsStopped()) {
    delay(500);
    switch(stepIndex) {
      case 8:
        Mforward(10);
        stepIndex++;
        break;
      case 9:
        Mdown(5);
        stepIndex++;
        break;
      case 10:
        Mbackward(10);
        stepIndex++;
        break;
      case 11:
        Mleft(30);
        stepIndex++;
        break;
      case 12:
        correctAngle();
        stepIndex++;
        break;
      default:
        break;
    }
  }
}

void comeBack() {
  RUN();
  if(allMotorsStopped()) {
    delay(500);
    switch(stepIndex) {
      case 14:
        MTleft(40);
        stepIndex++;
        break;
      case 15:
        Mleft(20);
        stepIndex++;
        break;
      case 16:
        correctAngle();
        stepIndex++;
        break;
      default:
        break;
    }
  }
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------

void loop() {
  pickUp();
  transport();
  dropOff();
  comeBack();
}