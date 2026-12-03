#pragma once

#include <Arduino.h>
#include <Servo.h>
#include "Bras.h"

extern Servo barrel;
extern Bras brasBacs;
extern Bras brasPinceAvant;
extern int pin_servo_barrel;

void ouvrir_pince();
void fermer_pince();
void lever_pince();
void baisser_pince();
void lever_bacs();
void baisser_bacs();
void ouvrir_pince();
void fermer_pince();
