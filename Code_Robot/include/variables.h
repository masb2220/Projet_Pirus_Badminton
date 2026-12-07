#pragma once

constexpr int dist_volant_pince = 4; //distance entre la detection d'un volant et la pince
constexpr int vitesse_var = 0.5; 
constexpr int tps_drivefor_volant = dist_volant_pince * vitesse_var; //temps pour avancer jusqu'au volant



const int dist_drivefor_ligne = 4; //distance à avancer apres avoir vu une ligne noire pour se replacer
const int tps_drivefor_ligne = dist_drivefor_ligne * vitesse_var; //temps pour avancer apres avoir tourné apres avoir vu une ligne noire
const int temps_par_couloir = 500;

const unsigned long tps_sortie_arene   = 800;  // Avancer d'1 longueur de robot après la ligne noire
const unsigned long tps_approche_bac   = 500;  // Avancer vers l'emplacement du bac après le virage à 90°
const unsigned long tps_recul_bac      = 600;  // Reculer pour enclencher/déposer le bac à l'arrière
const unsigned long tps_degagement_bac = 500;  // Avancer pour se dégager du bac
const unsigned long tps_retour_centre  = 1500; // Revenir approximativement vers le centre X avant de rentrer
const unsigned long tps_entree_arene   = 500;  // Franchir complètement la ligne noire au retour