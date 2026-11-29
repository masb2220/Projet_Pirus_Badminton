#include "Arduino.h"
#include "LibRobus.h"
#include "Servo.h"
#include "Bras.h"

Servo barrel;
Servo pince_gauche;
Servo pince_droite;

Bras brasBacs(CONFIG_BRAS_1);
Bras brasPinceAvant(CONFIG_BRAS_2);

int pin_servo_barrel = 9; // pin servo scoop

int angle_initial_servo_barrel = 0; //angle initial du servo scoop

int angle_final_servo_barrel = 90; //angle final du servo scoop





void ouvrir_pince() {
    barrel.write(angle_final_servo_barrel); //ouvrir le scoop   
}

void fermer_pince() {
    barrel.write(angle_initial_servo_barrel); //fermer le scoop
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