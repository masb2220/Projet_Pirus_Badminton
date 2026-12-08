#pragma once

#include <Arduino.h>

void bluetooth_init(long vitesse = 9600);
bool bluetooth_start_recu();
void bluetooth_envoyer_score(int score);

// Fonctions générales
bool bluetooth_recevoir(String &commande);
void bluetooth_envoyer(const String &message);


void couleur_init();
void couleur_reset();
bool couleur_est_rouge();
void couleur_compter_volant(); // à chaque volant, pour compter le nombre de volants rouges et le nombre total
int couleur_score(); // Nombre de volants ramasses sur la cible rouge (le score envoye a l'app)
extern int volants_total;

bool bluetooth_pause_demandee();   // true si l'app a envoye "PAUSE"
void bluetooth_attendre_reprise(); // bloque jusqu'a "RESTART"