#include <Wire.h>
#include "Adafruit_TCS34725.h"

//Creating sensor object
Adafruit_TCS34725 colorSensor=Adafruit_TCS34725(
  TCS34725_INTEGRATIONTIME_154MS,
  TCS34725_GAIN_1X
);

void setup() {
  Serial.begin(9600);

  //Initialize the sensor
  if(colorSensor.begin()) {
    Serial.println("TCS34725 detected");
  } else {
    Serial.println("Not detected");
    while(1);
  }
}

void loop() {
  uint16_t r, g, b, c;

  colorSensor.getRawData(&r, &g, &b, &c);

  //Serial.print("Red: "); Serial.println(r);
  //Serial.print("Green "); Serial.println(g);
  //Serial.print("Blue "); Serial.println(b);
  //Serial.print("Clear: "); Serial.println(c);

  if (r > 910 && g > 735 && b < 900) {
    Serial.println("Red ");
  }
  if (g < 735 && b < 900 && r < 910) {
    Serial.println("Green ");
  }
  if (b > 900 && g > 735 && r < 910) {
    Serial.println("Blue ");
  }

  delay(5000);
}