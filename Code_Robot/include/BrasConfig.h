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
};

// --- Paramètres bras à bacs (Servos 180°) ---
constexpr BrasConfig CONFIG_BRAS_1 = {
  .leftPin    = 6,
  .rightPin   = 7,
  .minPulseUs = 500,
  .maxPulseUs = 2500,
  .travelDeg  = 180,
  .rightDown  = 58,
  .rightUp    = 7,
  .leftDown   = 14,
  .leftUp     = 65,
  .steps      = 100,
  .stepMs     = 5
};

// --- Paramètres Pince avant (Servos 270°) ---
constexpr BrasConfig CONFIG_BRAS_2 = {
  .leftPin    = 5,    // À adapter selon ton branchement
  .rightPin   = 4,    // À adapter selon ton branchement
  .minPulseUs = 500,
  .maxPulseUs = 2500,
  .travelDeg  = 270,
  .rightDown  = 200,
  .rightUp    = 15,
  .leftDown   = 14,
  .leftUp     = 199,
  .steps      = 100,
  .stepMs     = 20
};