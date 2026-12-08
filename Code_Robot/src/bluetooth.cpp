#include <Arduino.h>
#include "bluetooth.h"
#include <Wire.h>
#include <Adafruit_TCS34725.h>

// HC-05 branche sur Serial3 : TX3 = pin 14, RX3 = pin 15
#define BT Serial3

static String tampon = "";  // accumule les caracteres en attendant le '\n'

static Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_50MS,
                                                 TCS34725_GAIN_4X);

static int nbCible = 0;  // volants sur la cible
int volants_total = 0;    // volants partout (sol et cible)


void couleur_init() {
  Wire.begin();  // I2C du Mega : SDA = pin 20, SCL = pin 21
  if (!tcs.begin()) {
    Serial.println("Capteur de couleur introuvable (verifier SDA/SCL)");
  }
}

void couleur_reset() {
  nbCible = 0;
  volants_total = 0;
}

bool couleur_est_rouge() {
  uint16_t r, g, b, c;
  tcs.getRawData(&r, &g, &b, &c);
// pour du blanc r et g et b sont environ semblable donc pour rouge (pas blanc) r>g
// valider avec la calibration du capteur
  return (r > 1.5 * g); 
}

void couleur_compter_volant() {
  if (couleur_est_rouge()) {
    nbCible++;
    volants_total++;
  } else {
    volants_total++;
  }
}

int couleur_score() {
  return nbCible;
}

void bluetooth_init(long vitesse) {
  BT.begin(vitesse);  // 9600 par defaut pour le HC-05 en mode normal
  tampon.reserve(32);
}

bool bluetooth_recevoir(String &commande) {
  while (BT.available() > 0) {
    char c = (char)BT.read();

    if (c == '\r') continue;  

    if (c == '\n') {
      if (tampon.length() == 0) continue;  // ligne vide
      commande = tampon;
      tampon = "";
      return true;  // message complet
    }

    if (tampon.length() < 30) tampon += c;
  }
  return false;
}

void bluetooth_envoyer(const String &message) {
  BT.println(message);
}

bool bluetooth_start_recu() {
  String cmd;
  if (bluetooth_recevoir(cmd)) {
    cmd.trim();
    cmd.toUpperCase();
    return (cmd == "START");
  }
  return false;
}

void bluetooth_envoyer_score(int score) {
  if (score < 0) score = 0;
  if (score > 5) score = 5;
  BT.println(score);  // envoie "0" a "5" suivi de '\n'
  while (BT.available() > 0) BT.read();
  tampon = "";
}


bool bluetooth_pause_demandee() {
  String cmd;
  if (bluetooth_recevoir(cmd)) {
    cmd.trim();
    cmd.toUpperCase();
    return (cmd == "PAUSE");
  }
  return false;
}

// Attend sur place jusqu'a recevoir REPRENDRE
void bluetooth_attendre_reprise() {
  String cmd;
  while (true) {
    if (bluetooth_recevoir(cmd)) {
      cmd.trim();
      cmd.toUpperCase();
      if (cmd == "RESTART") {
        return;
      }
    }
  }
}


/*
mettre dans setup:
couleur_init();
bluetooth_init(9600);

mettre au début de la loop:
 if (!bluetooth_start_recu()) {
    return;
    } 

couleur_reset(); // pour compter les volant à partir de 0

mettre à chaque ramassage de volant:
  couleur_compter_volant();


mettre pour le bouton pause, mettre après chaque séquence ?:
void verifier_pause() {
  if (bluetooth_pause_demandee()) {
    // arreter_moteurs();          // fonction a valider avec le déplacement
    bluetooth_attendre_reprise();  // la sequence reste figee ici
  }
}

mettre à la fin de la loop:
  bluetooth_envoyer_score(couleur_score());
*/