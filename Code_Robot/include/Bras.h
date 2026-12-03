#pragma once
#include <Servo.h>
#include "BrasConfig.h"

class Bras {
public:
  Bras(const BrasConfig& config);

  void init();
  void up();
  void down();
  void stop();
  void off();
  void resume();
  bool estEnHaut() const; // Renvoie true si le bras est en haut

private:
  BrasConfig cfg;
  Servo rightServo;
  Servo leftServo;
  int positionStep;
  bool stopped;

  int angleToPulse(int angle);
  void writePair();
  void moveTo(int targetStep);
  void checkTerminal();
  void sauvegarderPosition();
};