#include <Arduino.h>
#include "ramassage.h"
#include "deplacement.h"
#include "logique.h"
#include "bluetooth.h"
#include "LibRobus.h"
#include "logique_principale.h"

int usbStatus = 0; // 0 = USB débranché, 1 = USB branché
void beep(int times, int duration);
void setup() {
  Serial.begin(9600);
  pinMode(43, INPUT);
  while(digitalRead(43) == HIGH){
    Serial.println("Waiting for start button press...");
    delay(1000);
  };
  //digitalWrite(LED_BUILTIN, HIGH); // Turn on the built-in LED to indicate the robot is ready
  BoardInit();
  beep(2, 100);
  delay(5000);
  Setup_Deplacement();
  // Init Bluetooth ici si nécessaire

  barrel.attach(pin_servo_barrel);

  brasPinceAvant.init();
  if (brasPinceAvant.estEnHaut()) {
    baisser_pince(); 
  }

  brasBacs.init();
  if (brasBacs.estEnHaut()) {
    baisser_bacs();
  }

  ouvrir_pince();
}

void loop() {
    while(digitalRead(43) == HIGH){
      Serial.println("USB IS PLUGGED IN, PLEASE UNPLUG TO START THE ROBOT");
      usbStatus = 1;
      delay(1000);
    }
    if (usbStatus == 1) {
      Serial.println("USB UNPLUGGED, ROBOT STARTING");
      beep(2, 100); // Beep 2 times with 100ms duration
      delay(5000); // Wait for 5 seconds before starting the robot
      usbStatus = 0;
    }

  // 1. Lire les commandes Bluetooth (ex: passer etat à 1 pour démarrer, ou 0 pour stopper)
  // lire_bluetooth();

  // 2. Maintenir le suivi du gyroscope même quand le robot est au repos (etat 0)
  updateAngle();

 Serial.println("debut tes servos");
 fermer_pince();
 delay(500);
 ouvrir_pince();
 delay(500);
 lever_pince();
 delay(500);
 baisser_pince();
 delay(500);
 lever_bacs();
 delay(500);
  baisser_bacs();
  delay(500);
  Serial.println("fin tes servos");
}

void beep(int times, int duration) {
    for (int i = 0; i < times; i++) {
        AX_BuzzerON();
        delay(duration);
        AX_BuzzerOFF();
        delay(duration);
    }
}