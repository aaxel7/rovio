// Test de la partie 5 : constructeur, envoyer(), deplacer(), avancer()
// Rovio.h et Rovio.cpp doivent se trouver dans ce dossier
#include <SPI.h>
#include <Ethernet.h>
#include "Rovio.h"

byte mac[] = { 0x90, 0xA2, 0xDA, 0x4F, 0xB5, 0xC3 };  // à remplacer
IPAddress ipShield(192, 168, 0, 5);                  // à adapter
IPAddress ipRovio(192, 168, 0, 10);                   // 10 ou 20

EthernetClient client;
Rovio rovio(client, ipRovio);

void setup() {
    Serial.begin(9600);
    Ethernet.begin(mac, ipShield);
    delay(1000);
    Serial.println(F("Test de la partie 5"));
}

void loop() {
    
    rovio.avancer();
    delay(3000);
}
