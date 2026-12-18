#include <SPI.h>
#include <Ethernet.h>
#include "Rovio.h"

// entrées des boutons poussoirs
const int BP_AV = 2;   // Avant
const int BP_AR = 3;   // Arrière
const int BP_DR = 4;   // Droite
const int BP_GA = 5;   // Gauche

// codes renvoyés par lecturebp() (1 à 4 : mêmes valeurs que drive)
const int AUCUN   = 0;   // aucun bouton
const int AVANT   = 1;
const int ARRIERE = 2;
const int GAUCHE  = 3;
const int DROITE  = 4;
const int BASE    = 5;   // Droite + Gauche : retour à la base

byte mac[] = { 0x90, 0xA2, 0xDA, 0x00, 0x80, 0x52 };  // adresse MAC du shield
IPAddress ipShield(192, 168, 0, 50);                  // à adapter
IPAddress ipRovio(192, 168, 0, 10);                   // 10 ou 20

EthernetClient client;
Rovio rovio(client, ipRovio);

int lecturebp() {
    bool av = digitalRead(BP_AV) == LOW;
    bool ar = digitalRead(BP_AR) == LOW;
    bool dr = digitalRead(BP_DR) == LOW;
    bool ga = digitalRead(BP_GA) == LOW;
    if (dr && ga) {
        return BASE;
    }
    if (av) {
        return AVANT;
    }
    if (ar) {
        return ARRIERE;
    }
    if (ga) {
        return GAUCHE;
    }
    if (dr) {
        return DROITE;
    }
    return AUCUN;
}

void setup() {
    Serial.begin(9600);
    pinMode(BP_AV, INPUT_PULLUP);
    pinMode(BP_AR, INPUT_PULLUP);
    pinMode(BP_DR, INPUT_PULLUP);
    pinMode(BP_GA, INPUT_PULLUP);
    Ethernet.begin(mac, ipShield);
    delay(1000);
}

void loop() {
    // à compléter : appeler la méthode de rovio selon lecturebp()
}
