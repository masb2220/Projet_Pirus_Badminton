#include <Arduino.h>
#include <EEPROM.h>
#include "Bras.h"

Bras::Bras(const BrasConfig& config)
  : cfg(config), positionStep(0), stopped(false) {}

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

void Bras::sauvegarderPosition() {
  if (cfg.eepromAddr >= 0) {
    EEPROM.put(cfg.eepromAddr, positionStep);
  }
}

void Bras::checkTerminal() {
  static char buf[16];
  static byte idx = 0;

  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (idx > 0) {
        buf[idx] = '\0';
        if (strcmp(buf, "stop") == 0 || strcmp(buf, "s") == 0) {
          stop();
        } else if (strcmp(buf, "off") == 0) {
          off();
        } else if (strcmp(buf, "go") == 0) {
          resume();
        }
        idx = 0;
      }
    } else if (idx < sizeof(buf) - 1) {
      buf[idx++] = c;
    }
  }
}

void Bras::moveTo(int targetStep) {
  while (positionStep != targetStep) {
    checkTerminal();
    if (stopped) {
      sauvegarderPosition(); // Enregistre la position intermédiaire en cas d'arrêt
      return;
    }

    positionStep += (positionStep < targetStep) ? 1 : -1;
    writePair();

    delay(cfg.stepMs);
  }
  sauvegarderPosition(); // Enregistre la position finale (0 ou steps)
}

void Bras::init() {
  stopped = false;

  // Lecture de la dernière position connue en EEPROM
  if (cfg.eepromAddr >= 0) {
    int savedStep = 0;
    EEPROM.get(cfg.eepromAddr, savedStep);

    // Sur un Arduino neuf, l'EEPROM vaut -1 (0xFFFF) : on sécurise
    if (savedStep >= 0 && savedStep <= cfg.steps) {
      positionStep = savedStep;
    } else {
      positionStep = 0;
    }
  }

  noInterrupts();
  rightServo.attach(cfg.rightPin, cfg.minPulseUs, cfg.maxPulseUs);
  leftServo.attach(cfg.leftPin, cfg.minPulseUs, cfg.maxPulseUs);
  writePair(); // Maintient directement la position sauvegardée sans à-coup
  interrupts();
}

void Bras::up() {
  checkTerminal();
  if (!stopped) moveTo(cfg.steps);
}

void Bras::down() {
  checkTerminal();
  if (!stopped) moveTo(0);
}

void Bras::stop() {
  stopped = true;
  sauvegarderPosition();
  Serial.println(F("STOP : servos figes. Envoie 'go' pour reprendre."));
}

void Bras::off() {
  stopped = true;
  sauvegarderPosition();
  rightServo.detach();
  leftServo.detach();
  Serial.println(F("OFF : signal coupe (servos relaches)."));
}

void Bras::resume() {
  stopped = false;
  if (!rightServo.attached()) {
    init();
  }
  Serial.println(F("GO : reprise des mouvements."));
}

bool Bras::estEnHaut() const {
  return positionStep >= (cfg.steps / 2);
}