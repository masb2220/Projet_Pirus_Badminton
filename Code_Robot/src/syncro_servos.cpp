#include "Bras.h"

Bras::Bras(const BrasConfig& config)
  : cfg(config), positionStep(0) {}

int Bras::angleToPulse(int angle) {
  return map(angle, 0, cfg.travelDeg, cfg.minPulseUs, cfg.maxPulseUs);
}

void Bras::writePair() {
  int rightPulse = map(positionStep, 0, cfg.steps,
                       angleToPulse(cfg.rightDown), angleToPulse(cfg.rightUp));
  int leftPulse  = map(positionStep, 0, cfg.steps,
                       angleToPulse(cfg.leftDown), angleToPulse(cfg.leftUp));

  rightServo.writeMicroseconds(rightPulse);
  leftServo.writeMicroseconds(leftPulse);
}

void Bras::moveTo(int targetStep) {
  while (positionStep != targetStep) {
    positionStep += (positionStep < targetStep) ? 1 : -1;

    noInterrupts();
    writePair();
    interrupts();

    delay(cfg.stepMs); // Pause de quelques ms entre chaque micro-pas
  }
}

void Bras::init() {
  noInterrupts();
  rightServo.attach(cfg.rightPin, cfg.minPulseUs, cfg.maxPulseUs);
  leftServo.attach(cfg.leftPin, cfg.minPulseUs, cfg.maxPulseUs);
  writePair();
  interrupts();
}

void Bras::up() {
  moveTo(cfg.steps);
}

void Bras::down() {
  moveTo(0);
}