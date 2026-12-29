#include <Arduino.h>
#line 1 "C:\\Users\\Maxim\\Documents\\Arduino\\Projet_Mega\\Projet_Mega.ino"
// Projet_Mega - radar à ultrasons (Arduino Mega 2560)
// Un servomoteur SG90 fait pivoter un capteur HC-SR04 de 0 à 180 degrés,
// aller puis retour. À chaque position, on mesure la distance du premier
// obstacle et on l'envoie au PC sous la forme "angle,distance".
//
// Câblage du servomoteur SG90 :
//   fil orange -> 9      fil rouge -> 5V      fil brun -> GND
//
// Câblage du capteur HC-SR04 :
//   VCC -> 5V     Trig -> 6     Echo -> 7     GND -> GND
//
// Pour lire les mesures : tâche "Arduino: Moniteur série" (115200 bauds).

#include <Servo.h>

const int BROCHE_SERVO = 9;
const int TRIG = 6;  // on y envoie l'ordre de mesurer
const int ECHO = 7;  // on y lit le retour de l'écho

// Limites du balayage, en degrés (le SG90 va de 0 à 180)
const int ANGLE_MIN = 0;
const int ANGLE_MAX = 180;

// Écart entre deux mesures, en degrés. Plus petit = balayage plus fin et plus lent.
const int PAS = 2;

// Temps laissé au servo pour atteindre sa position avant de mesurer, en millisecondes
const int ATTENTE = 40;

Servo servo;

#line 32 "C:\\Users\\Maxim\\Documents\\Arduino\\Projet_Mega\\Projet_Mega.ino"
void setup();
#line 45 "C:\\Users\\Maxim\\Documents\\Arduino\\Projet_Mega\\Projet_Mega.ino"
int mesurerDistance();
#line 61 "C:\\Users\\Maxim\\Documents\\Arduino\\Projet_Mega\\Projet_Mega.ino"
void mesurerA(int angle);
#line 69 "C:\\Users\\Maxim\\Documents\\Arduino\\Projet_Mega\\Projet_Mega.ino"
void loop();
#line 32 "C:\\Users\\Maxim\\Documents\\Arduino\\Projet_Mega\\Projet_Mega.ino"
void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  Serial.begin(115200);

  // Le servo rejoint son point de départ ; on lui laisse le temps d'y arriver
  servo.attach(BROCHE_SERVO);
  servo.write(ANGLE_MIN);
  delay(1000);
}

// Mesure la distance du premier obstacle, en centimètres.
// Renvoie 0 si aucun écho n'est revenu (rien à moins de 4 mètres environ).
int mesurerDistance() {
  // Une impulsion de 10 µs sur Trig déclenche l'envoi des ultrasons
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  // Echo reste à 1 pendant l'aller-retour du son. On abandonne après 25 ms.
  unsigned long duree = pulseIn(ECHO, HIGH, 25000);

  // Le son met environ 58 µs pour faire 1 cm aller-retour
  return duree / 58;
}

// Place le servo à l'angle demandé, mesure, et envoie le résultat au PC
void mesurerA(int angle) {
  servo.write(angle);
  delay(ATTENTE);
  Serial.print(angle);
  Serial.print(",");
  Serial.println(mesurerDistance());
}

void loop() {
  // Aller : de ANGLE_MIN à ANGLE_MAX
  for (int angle = ANGLE_MIN; angle <= ANGLE_MAX; angle += PAS) {
    mesurerA(angle);
  }
  // Retour : de ANGLE_MAX à ANGLE_MIN
  for (int angle = ANGLE_MAX; angle >= ANGLE_MIN; angle -= PAS) {
    mesurerA(angle);
  }
}

