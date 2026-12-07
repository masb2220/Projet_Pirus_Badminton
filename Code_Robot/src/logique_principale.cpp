#include <Arduino.h>
#include <ramassage.h>
#include "bluetooth.h"
#include "deplacement.h"
#include "logique.h"
#include "variables.h"

int etat = 0;           // 0: repos, 1: ramassage de volants, 2: gestion du bac, 3: manuel
int etatRamassage = 2;  // 2: balayage, 3: récupération volant, 4: demi-tour ligne noire
int etatBac = 1;        // Sous-états pour la sortie et l'échange de bac
int nb_volants = 0;     // Nombre de volants ramassés dans le bac actuel
int bacActif = 1;       // 1 = premier bac (ex: jaune), 2 = deuxième bac (ex: rouge)



void ramasser_volant() {
    fermer_pince();
    waitTracking(500);
    lever_pince();
    waitTracking(50);
    ouvrir_pince();
    waitTracking(500);
    baisser_pince();
    waitTracking(50);
    nb_volants++;
}

void cases() {
    switch (etat) {
        case 0: // Repos : attente du signal de la télécommande
            break;

        case 1: // Ramassage de volants
            switch (etatRamassage) {
                case 2: { // Avancer en ligne droite jusqu'à un volant ou la ligne noire
                    int resultat = driveUntilColor("Black");

                    if (resultat == 2) {      // Volant détecté (pin 15)
                        etatRamassage = 3;
                    }
                    else if (resultat == 1) { // Ligne noire atteinte (haut ou bas)
                        etatRamassage = 4;
                    }
                    break;
                }

                case 3: // Récupération du volant
                   
                    ramasser_volant();
                    couleur_compter_volant();

                    if (nb_volants > 4) {
                        etat = 2;
                        etatBac = 1;
                    } else {
                        etatRamassage = 2;
                    }
                    break;

                case 4: { // Ligne noire atteinte : mise à jour position + demi-tour en zigzag
                   
                    break;
                }
            }
            break;

        case 2: // Gestion / échange de bac
            switch (etatBac) {
                case 1: { 
                }

                case 2: { 
                    break;
                }

                case 3: { 
                    break;
                }

                case 4: { 
                    break;
                }
              }
                

        case 3: // Contrôle manuel
            break;
    }
}