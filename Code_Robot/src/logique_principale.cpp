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
                case 1: { // Étape 1 : Se recentrer en X dans l'arène et pointer vers -y (180°)
                    int milieuX = NB_COULOIRS / 2;
                    int deltaCouloirs = milieuX - posX;

                    if (deltaCouloirs != 0) {
                        float capLateral = (deltaCouloirs > 0) ? 90.0f : -90.0f;
                        turnToHeading(capLateral);
                        waitTracking(200);

                        driveFor((unsigned long)abs(deltaCouloirs) * temps_par_couloir);
                        posX = milieuX;
                        waitTracking(200);
                    }

                    turnToHeading(180.0f); // Nez vers le bas (-y)
                    waitTracking(200);
                    etatBac = 2;
                    break;
                }

                case 2: { // Étape 2 : Sortir de l'arène et recalibrer Y sur la ligne noire
                    driveUntilColor("Black");
                    estEnHaut = false; // Recalibrage y = 0
                    waitTracking(200);

                    driveFor(tps_sortie_arene); // Dégager complètement l'arène
                    waitTracking(200);
                    etatBac = 3;
                    break;
                }

                case 3: { // Étape 3 : Aller déposer le bac plein actuel
                    float capVersBacDepot = (bacActif == 1) ? -90.0f : 90.0f;
                    const char* couleurDepot = (bacActif == 1) ? "Red" : "Yellow";

                    turnToHeading(capVersBacDepot);
                    waitTracking(200);

                    // Avancer jusqu'au ruban rouge ou jaune (en ignorant le capteur IR volant)
                    driveUntilColor(couleurDepot);
                    waitTracking(200);

                    // Tourner vers la position du bac (-y = 180°), avancer, puis faire demi-tour (0°) pour présenter l'arrière
                    turnToHeading(180.0f);
                    waitTracking(200);
                    driveFor(tps_approche_bac);
                    waitTracking(200);

                    turnToHeading(0.0f); // Demi-tour : l'arrière du robot fait face au bac
                    waitTracking(200);
                    driveBackwardFor(tps_recul_bac);
                    waitTracking(200);

                    // Déposer le bac plein
                    baisser_bacs();
                    waitTracking(500);

                    // Avancer pour se dégager du bac déposé
                    driveFor(tps_degagement_bac);
                    waitTracking(200);

                    etatBac = 4;
                    break;
                }

                case 4: { // Étape 4 : Aller chercher l'autre bac vide
                    // On bascule sur l'autre bac
                    bacActif = (bacActif == 1) ? 2 : 1;

                    float capVersNouveauBac = (bacActif == 1) ? -90.0f : 90.0f;
                    const char* couleurNouveauBac = (bacActif == 1) ? "Red" : "Yellow";

                    turnToHeading(capVersNouveauBac);
                    waitTracking(200);

                    // Traverser jusqu'au ruban de l'autre bac
                    driveUntilColor(couleurNouveauBac);
                    waitTracking(200);

                    // Se positionner dos au bac vide
                    turnToHeading(180.0f);
                    waitTracking(200);
                    driveFor(tps_approche_bac);
                    waitTracking(200);

                    turnToHeading(0.0f); // Demi-tour : arrière face au bac vide
                    waitTracking(200);
                    driveBackwardFor(tps_recul_bac);
                    waitTracking(200);

                    // Ramasser / verrouiller le bac vide
                    lever_bacs();
                    waitTracking(500);

                    // Avancer pour sortir de l'emplacement du bac
                    driveFor(tps_degagement_bac);
                    waitTracking(200);

                    etatBac = 5;
                    break;
                }

                case 5: { // Étape 5 : Revenir vers le centre et rentrer dans l'arène
                    // Si on vient de prendre le bac 1 (à gauche), on va vers la droite (90°), et inversement
                    float capVersCentre = (bacActif == 1) ? 90.0f : -90.0f;

                    turnToHeading(capVersCentre);
                    waitTracking(200);
                    driveFor(tps_retour_centre);
                    waitTracking(200);

                    // Pointer vers le haut (+y = 0°) pour rentrer dans l'arène
                    turnToHeading(0.0f);
                    waitTracking(200);

                    // Franchir la ligne noire du bas (y = 0)
                    driveUntilColor("Black");
                    driveFor(tps_entree_arene); // Avancer un peu à l'intérieur pour ne pas redétecter la ligne noire
                    waitTracking(200);

                    // Réinitialiser les compteurs et reprendre le ramassage
                    nb_volants = 0;
                    posX = NB_COULOIRS / 2;
                    estEnHaut = false;
                    etatBac = 1;
                    etatRamassage = 2;
                    etat = 1;
                    break;
                }
            }
            break;

        case 3: // Contrôle manuel
            break;
    }
}