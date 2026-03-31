#include <Arduino.h>
#line 1 "C:\\Users\\louka\\Downloads\\sketch_feb17_copy_20260331142959\\sketch_feb17_copy_20260331142959.ino"
const int TRIG_PIN   = 3;
const int ECHO_PIN   = 2;
const int LED_PIN    = 4;
const int BUTTON_PIN = 6;
 
bool systemOn       = false; // etat du système
bool lastButtonState = HIGH; // etat précédent du bouton
float delayLed = 1000;
 
#line 10 "C:\\Users\\louka\\Downloads\\sketch_feb17_copy_20260331142959\\sketch_feb17_copy_20260331142959.ino"
void setup();
#line 18 "C:\\Users\\louka\\Downloads\\sketch_feb17_copy_20260331142959\\sketch_feb17_copy_20260331142959.ino"
void loop();
#line 10 "C:\\Users\\louka\\Downloads\\sketch_feb17_copy_20260331142959\\sketch_feb17_copy_20260331142959.ino"
void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN,   OUTPUT);
  pinMode(ECHO_PIN,   INPUT);
  pinMode(LED_PIN,    OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
}
 
void loop() {
  // lecture bouton depart
  bool currentButtonState = digitalRead(BUTTON_PIN);
 
  if (lastButtonState == HIGH && currentButtonState == LOW) {
    // front descendant
    systemOn = !systemOn; // toggle on/off
    delay(50);
  }
 
  lastButtonState = currentButtonState;
 
  // code si syteme off
  if (!systemOn) {
    digitalWrite(LED_PIN,    LOW);
    return;
  }
 
  // code si syteme on
 
  // envoyer impulsion trig
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
 
  // mesurer le temps de retour echo
  long duree = pulseIn(ECHO_PIN, HIGH);
 
  // calculer la distance
  float distance = duree * 0.034 / 2;
  delayLed = distance * 2;
 
  // affichage et actions selon distance au choix
  if (distance >= 0 && distance <= 400) {
    Serial.print("Distance : ");
    Serial.print(distance, 2);
    Serial.println(" cm");
 
    if (distance <= 400) {
      digitalWrite(LED_PIN, HIGH);
      delay(delayLed);
      digitalWrite(LED_PIN, LOW);
      delay(delayLed);
    } else {
      digitalWrite(LED_PIN, LOW);
      delay(10);
    }
 
  } else {
    digitalWrite(LED_PIN, LOW);
    delay(10);
  }
}


