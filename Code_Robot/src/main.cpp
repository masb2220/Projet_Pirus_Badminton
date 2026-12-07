#include <Arduino.h>
#include "ramassage.h"
#include "deplacement.h"
#include "LibRobus.h"


void setup() {
  Serial.begin(9600);
  BoardInit();
  Setup_Deplacement();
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

  ouvrir_pince();

}

void loop() {
  delay(4000);
  fermer_pince();
  delay(1000);
  lever_pince();
  delay(1000);
  ouvrir_pince();
  delay(1000);
  baisser_pince();
  
}