#include <Arduino.h>
#include "ramassage.h"



// put function declarations here:
int myFunction(int, int);
int bonsoir(){
  return 1;
}

void setup(){
  Serial.begin(9600);
  Serial.println("Initialisation des servos...");
barrel.attach(pin_servo_barrel); //attacher les servos à la librairie servo

brasBacs.init();
brasPinceAvant.init();
}

void loop() {
  lever_bacs();
  delay(1000);
  Serial.println("bac up");
  baisser_bacs();
  delay(1000);
  Serial.println("bac down");
  lever_pince();
  delay(1000);
  Serial.println("pince up");
  baisser_pince();
  delay(1000);
  Serial.println("pince down");
}

//bonsoir
