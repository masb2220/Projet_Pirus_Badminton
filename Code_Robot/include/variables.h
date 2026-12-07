#pragma once

constexpr int dist_volant_pince = 4; //distance entre la detection d'un volant et la pince
constexpr int vitesse_var = 0.5; 
constexpr int tps_drivefor_volant = dist_volant_pince * vitesse_var; //temps pour avancer jusqu'au volant



const int dist_drivefor_ligne = 4; //distance à avancer apres avoir vu une ligne noire pour se replacer
const int tps_drivefor_ligne = dist_drivefor_ligne * vitesse_var; //temps pour avancer apres avoir tourné apres avoir vu une ligne noire