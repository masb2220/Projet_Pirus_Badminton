#include <Arduino.h>
#include "ramassage.h"

void setup() {
  Serial.begin(9600);
  Serial.println(F("Commandes terminal : stop (figer), off (couper), go (reprendre)"));

  barrel.attach(pin_servo_barrel);

  brasPinceAvant.init();

if (brasPinceAvant.estEnHaut()) {
  Serial.println(F("Memoire : la pince etait en HAUT."));
  baisser_pince(); 
} else {
  Serial.println(F("Memoire : la pince etait en BAS.")); 
}

brasBacs.init();
  if (brasBacs.estEnHaut()) {
    Serial.println(F("Memoire : les bacs etaient en HAUT."));
    baisser_bacs();
  } else {
    Serial.println(F("Memoire : les bacs etaient en BAS."));
  }

}

void loop() {
  delay(5000);
  Serial.println(F("bacs up"));
  lever_bacs();
  delay(5000);

  Serial.println(F("bacs down"));
  baisser_bacs();
  
}