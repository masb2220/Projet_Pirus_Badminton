#pragma once
#include <Arduino.h>

struct BrasConfig {
  byte leftPin;
  byte rightPin;
  int minPulseUs;
  int maxPulseUs;
  int travelDeg;
  int rightDown;
  int rightUp;
  int leftDown;
  int leftUp;
  int steps;
  unsigned long stepMs;
  int eepromAddr; // Adresse en mémoire permanente (-1 pour désactiver)
};

// --- Paramètres bras à bacs (Servos 180°) ---
constexpr BrasConfig CONFIG_BRAS_1 = {
  .leftPin    = 13,
  .rightPin   = 7,
  .minPulseUs = 500,
  .maxPulseUs = 2500,
  .travelDeg  = 180,
  .rightDown  = 58,
  .rightUp    = 30,
  .leftDown   = 14,
  .leftUp     = 44,
  .steps      = 100,
  .stepMs     = 2,
  .eepromAddr = 0   // Case mémoire 0
};

// --- Paramètres Pince avant (Servos 270°) ---
constexpr BrasConfig CONFIG_BRAS_2 = {
  .leftPin    = 4,    //BRANCHER COMME DANAS LE EXCEL PAS COMME ICI!!!!!!
  .rightPin   = 11,    //BRANCHER COMME DANAS LE EXCEL PAS COMME ICI!!!!!!
  .minPulseUs = 500,
  .maxPulseUs = 2500,
  .travelDeg  = 270,
  .rightDown  = 12,
  .rightUp    = 216,
  .leftDown   = 260,
  .leftUp     = 59,
  .steps      = 200,
  .stepMs     = 10,
  .eepromAddr = 4   // Case mémoire 4
};