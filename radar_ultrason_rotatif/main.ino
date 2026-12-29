// Projet_Mega - radar à ultrasons (Arduino Mega 2560)
// Un servomoteur SG90 fait pivoter un capteur HC-SR04 de 0 à 180 degrés,
// aller puis retour. À chaque position, on mesure la distance du premier
// obstacle et on l'envoie au PC sous la forme "angle,distance".
//
#include <Servo.h>

const int SERVO = 9;
const int TRIG = 6;  // écriture d'ordre au SG90
const int ECHO = 7;  // lecture de données du HC-SR04

// Limites du balayage, en degrés
const int ANGLE_MIN = 0;
const int ANGLE_MAX = 180;

// Écart entre deux mesures, en degrés
const int PAS = 2;

const int WAIT = 40;

Servo servo;

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  Serial.begin(115200);

  // Placement à l'angle de départ, 0 degré
  servo.attach(SERVO);
  servo.write(ANGLE_MIN);
  delay(1000);
}

// Mesure la distance du premier obstacle, en centimètres.
// Renvoie 0 si aucun écho n'est revenu
int computeDistance() {
  // Une impulsion de 10 µs sur Trig déclenche l'envoi des ultrasons
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  // Echo reste à 1 pendant l'aller-retour du son. On abandonne après 25 ms.
  unsigned long time = pulseIn(ECHO, HIGH, 25000);

  // Le son met environ 58 µs pour faire 1 cm aller-retour
  return time / 58;
}

// Place le servo à l'angle demandé, mesure, et envoie le résultat au PC
void computeA(int angle) {
  servo.write(angle);
  delay(WAIT);
  Serial.print(angle);
  Serial.print(",");
  Serial.println(computeDistance());
}

void loop() {
  // Aller : de ANGLE_MIN à ANGLE_MAX
  for (int angle = ANGLE_MIN; angle <= ANGLE_MAX; angle += PAS) {
    computeA(angle);
  }
  // Retour : de ANGLE_MAX à ANGLE_MIN
  for (int angle = ANGLE_MAX; angle >= ANGLE_MIN; angle -= PAS) {
    computeA(angle);
  }
}
