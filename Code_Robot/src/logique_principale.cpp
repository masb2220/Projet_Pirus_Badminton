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
                    // driveFor(tps_drivefor_volant); // Décommenter si le capteur déclenche trop tôt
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
                    waitTracking(200);

                    // 1. On vient de traverser l'arène : on inverse l'extrémité atteinte
                    estEnHaut = !estEnHaut;

                    // 2. Si on touche le bord droit ou gauche, on inverse le sens de décalage en X
                    if (sensBalayageX == 1 && posX >= NB_COULOIRS - 1) {
                        sensBalayageX = -1;
                    } else if (sensBalayageX == -1 && posX <= 0) {
                        sensBalayageX = 1;
                    }

                    // 3. Calcul du sens de rotation (+90 = droite, -90 = gauche)
                    // En haut (cap 0°) : +90 pour aller vers +x, -90 pour aller vers -x
                    // En bas (cap 180°) : -90 pour aller vers +x, +90 pour aller vers -x
                    float virage = estEnHaut ? (90.0f * sensBalayageX) : (-90.0f * sensBalayageX);

                    turn(virage);
                    waitTracking(200);
                    driveFor(dist_drivefor_ligne); // Décalage d'un couloir
                    posX += sensBalayageX;          // Mise à jour de la mémoire X
                    waitTracking(200);
                    turn(virage);
                    waitTracking(200);

                    etatRamassage = 2;
                    break;
                }
            }
            break;

        case 2: // Gestion / échange de bac
            switch (etatBac) {
                case 1: { // Étape 1 : Se recentrer approximativement vers le milieu X et pointer vers -y (180°)
                    int milieuX = NB_COULOIRS / 2; // Couloir 5 sur 10
                    int deltaCouloirs = milieuX - posX;

                    if (deltaCouloirs != 0) {
                        // Orienter vers +x (90°) si delta > 0, ou vers -x (-90°) si delta < 0
                        float capLateral = (deltaCouloirs > 0) ? 90.0f : -90.0f;
                        turnToHeading(capLateral);
                        waitTracking(200);

                        // Avancer du nombre de couloirs manquants pour atteindre le milieu
                        driveFor((unsigned long)abs(deltaCouloirs) * dist_drivefor_ligne);
                        posX = milieuX;
                        waitTracking(200);
                    }

                    // Pointer le nez vers le bas (-y = 180°) pour sortir vers les bacs
                    turnToHeading(180.0f);
                    waitTracking(200);
                    etatBac = 2;
                    break;
                }

                case 2:
                    // Étape 2 : Avancer jusqu'à la ligne noire de sortie (y = 0) pour recalibrer
                    // (On coderai ici la suite : driveUntilColor("Black"), sortie de longueur du robot, puis jaune/rouge)
                    break;
            }
            break;

        case 3: // Contrôle manuel
            break;
    }
}