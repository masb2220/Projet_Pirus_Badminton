#pragma once
#include <Servo.h>
#include "BrasConfig.h"

class Bras {
public:
  Bras(const BrasConfig& config);

  void init();
  void up();
  void down();

private:
  BrasConfig cfg;
  Servo rightServo;
  Servo leftServo;
  int positionStep;

  int angleToPulse(int angle);
  void writePair();
  void moveTo(int targetStep);
};