#include <Arduino.h>
#include <ramassage.h>
#include "bluetooth.h"
#include "deplacement.h"
#include "logique.h"
#include "variables.h"

int etat = 0;           // 0: repos, 1: ramassage de volants, 2: gestion du bac
int etatRamassage = 2;  // 2: roaming/scan, 3: récupération du volant
int etatBac = 1;        // Sous-états pour l'échange de bac
int nb_volants = 0;      // Nombre de volants ramassés

int avancer_et_detecter(){
  // Code pour détecter un volant avec le scanner,
  //Retourne 1 si un volant est détecté, sinon 0
}

void ramasser_volant() {
        fermer_pince(); 
        delay(500); // Attendre que la pince se ferme
        lever_pince(); 
        delay(50); // Attendre en haut un peu par précaution
        ouvrir_pince();
        delay(500); // Attendre que la pince s'ouvre
        baisser_pince();
        delay(50); // Attendre en bas un peu par précaution
        nb_volants++; // Incrémenter le compteur temporaire de volants ramassés
  
}


void cases(int num_case) {


switch (etat) {
  case 0: //repos, on attend le signal de la telecommande
    // Quand le signal est reçu :
    // etat = 1;
    // etatRamassage = 2;
    break;

  case 1: // Ramassage de volants
    switch (etatRamassage) {
      case 2: //avancer et détecter normalement
      
       if(avancer_et_detecter() == 0){ //On ne detecte pas de volant, on continue à avancer
        etatRamassage = 2;
       }

       else if(avancer_et_detecter() == 1){ //On deteccte un volant, on le ramasse
        etatRamassage = 3;
       }

       else if(avancer_et_detecter() == 2){ //On detecte un ligne noire, on va se tourner
        etatRamassage = 4;
        break;
       }
      
      
       case 3: //on a détecté un volant, on le ramasse

        driveFor(tps_drivefor_volant); // Avancer pour ramasser le volant
        //delay(tps_drivefor_volant); // Attendre le temps qu'avancer vers le volant prends

        ramasser_volant(); // Ramasser le volant et incrementer nb_volants
        couleur_compter_volant(); // Compter le volant ramassé pour les stats


        if (nb_volants > 4) {
          etat = 2; //echange de bac (on passe au switch du bac)
          etatBac = 1; //on initialise le sous-état du bac
        } 
        else {
          etatRamassage = 2; //on retourne en mode roaming
        }
        break;
      
      case 4: //on detecte une ligne noire, on va se tourner
        
      turn(90); //on tourne de 90 
      driveFor(dist_drivefor_ligne); //on avance un peu pour se replacer
      turn(90);

      etatRamassage = 2; //on retourne en mode roaming

      break;



    }
    break;

  case 2: // Gestion / échange de bac
    switch (etatBac) {
      case 1:
      

      case 2:
        // Étape supplémentaire pour le bac si nécessaire
        break;
    }

    case 3: //controle manuel


    break;
}