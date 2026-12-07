#include <Arduino.h>
#include "ramassage.h"
#include "deplacement.h"
#include "logique.h"
#include "bluetooth.h"
#include "LibRobus.h"
#include "logique_principale.h"

void setup() {
  Serial.begin(9600);
  BoardInit();
  Setup_Deplacement();
  // Init Bluetooth ici si nécessaire

  barrel.attach(pin_servo_barrel);

  brasPinceAvant.init();
  if (brasPinceAvant.estEnHaut()) {
    baisser_pince(); 
  }

  brasBacs.init();
  if (brasBacs.estEnHaut()) {
    baisser_bacs();
  }

  ouvrir_pince();
}

void loop() {
  // 1. Lire les commandes Bluetooth (ex: passer etat à 1 pour démarrer, ou 0 pour stopper)
  // lire_bluetooth();

  // 2. Maintenir le suivi du gyroscope même quand le robot est au repos (etat 0)
  updateAngle();

  // 3. Exécuter l'état courant
  cases();
}