#include "Arduino.h"
#include "Servo.h"
#include "Bras.h"
#include "ramassage.h"

Servo barrel;
Servo pince_gauche;
Servo pince_droite;

Bras brasBacs(CONFIG_BRAS_1);
Bras brasPinceAvant(CONFIG_BRAS_2);

int pin_servo_barrel = 10; // pin servo scoop

int angle_initial_servo_barrel = 0; //angle initial du servo scoop

int angle_final_servo_barrel = 170; //angle final du servo scoop





void ouvrir_pince() {
    barrel.write(0); //ouvrir le scoop   
}

void fermer_pince() {
    barrel.write(170); //fermer le scoop
}

void lever_pince() {
    brasPinceAvant.up();
}

void baisser_pince() {
    brasPinceAvant.down();
}

void lever_bacs() {
    brasBacs.up();
}

void baisser_bacs() {
    brasBacs.down();
}