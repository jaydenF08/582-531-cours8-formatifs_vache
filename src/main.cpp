#include <Arduino.h>

#include <FastLED.h>
// CRGB keyPixel;
CRGB monPixel;

#define BROCHE_ATOM_FIL_BLANC 32
#define BROCHE_ATOM_FIL_JAUNE 26
#define BROCHE_ATOM_BOUTON 39
#define BROCHE_ATOM_PIXEL 27
#define MA_BROCHE_ANGLE 32
#define MA_BROCHE_LUMIERE 32


#include <M5_PbHub.h>
M5_PbHub myPbHub;

#include <MicroOscSlip.h>
// Le nombre 128 entre les < > ci-dessous est le nombre maximal d'octets réservés pour les messages entrants.
// Les messages sortants sont écrits directement sur la sortie et ne nécessitent pas de réservation d'octets supplémentaires.
MicroOscSlip<128> monOsc(&Serial);


#define KEY_CHANNEL_ANGLE 0
#define KEY_CHANNEL_LIGHT 1

void setup()
{
  Wire.begin();
  myPbHub.begin();
  Serial.begin(115200);
}

void loop()
{

  Serial.println();
  delay(100);

  int maLectureAnalogique = myPbHub.analogRead(KEY_CHANNEL_ANGLE);
  monOsc.sendInt("/angle", maLectureAnalogique);

  int maLectureLumiere = myPbHub.analogRead(KEY_CHANNEL_LIGHT);
  monOsc.sendInt("/light", maLectureLumiere);

  FastLED.show();

  delay(20);
}