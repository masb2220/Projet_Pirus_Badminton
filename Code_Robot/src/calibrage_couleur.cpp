#include "Arduino.h"
#include "Adafruit_TCS34725.h"
#include "LibRobus.h"

Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_24MS, TCS34725_GAIN_16X);
int Green = 0;
int Red = 0;
int Blue = 0;

void setup() {
  Serial.begin(9600);
  BoardInit();
}

void loop() {
    Serial.println("Color Calibration Test");
    for (int i = 0; i < 10; i++) {
        uint16_t r, g, b, c;
        tcs.getRawData(&r, &g, &b, &c);
        Green += g;
        Red += r;
        Blue += b;
        delay(200);
    }
    Green /= 10;
    Red /= 10;
    Blue /= 10;

    Serial.print("Average Red: ");
    Serial.println(Red);
    Serial.print("Average Green: ");
    Serial.println(Green);
    Serial.print("Average Blue: ");
    Serial.println(Blue);
    delay(10000); // Stop the loop after one calibration
}