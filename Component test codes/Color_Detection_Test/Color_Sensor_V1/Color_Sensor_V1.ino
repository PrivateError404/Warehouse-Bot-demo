#include <Wire.h>
#include "Adafruit_TCS34725.h"

Adafruit_TCS34725 tcs = Adafruit_TCS34725(
  TCS34725_INTEGRATIONTIME_154MS, 
  TCS34725_GAIN_4X
);


void setup() {
  Serial.begin(9600);
  if (tcs.begin()) {
    //Serial.println("Color sensor connected.");
  } else {
    //Serial.println("No TCS34725 found.");
    while (1);
  }
}

void loop() {
  uint16_t r, g, b, c;
  tcs.getRawData(&r, &g, &b, &c);


  //Serial.print("R: "); Serial.print(r);
  //Serial.print(" G: "); Serial.print(g);
  //Serial.print(" B: "); Serial.print(b);
  //Serial.print(" C: "); Serial.print(c);

    // Determine dominant color
    if (r > g && r > b) {
      Serial.println("Detected Color: RED");
    } else if (b > r && b > g && c > 50000) {
      Serial.println("Detected Color: BLUE");
    } else if (g > r && g < b && c < 50000 ) {
      Serial.println("Detected Color: GREEN");
    } else {
      Serial.println("Detected Color: UNKNOWN");
    }

  delay(500);
}