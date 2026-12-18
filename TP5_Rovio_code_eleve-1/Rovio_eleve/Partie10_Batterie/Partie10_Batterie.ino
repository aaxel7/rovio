// Test de la partie 10 : batterie, retour à la base, destructeur
// Rovio.h et Rovio.cpp doivent se trouver dans ce dossier
#include <SPI.h>
#include <Ethernet.h>
#include "Rovio.h"

byte mac[] = { 0x90, 0xA2, 0xDA, 0x00, 0x80, 0x52 };  // à remplacer
IPAddress ipShield(192, 168, 0, 50);                  // à adapter
IPAddress ipRovio(192, 168, 0, 10);                   // 10 ou 20

EthernetClient client;
Rovio rovio(client, ipRovio);

void setup() {
    Serial.begin(9600);
    Ethernet.begin(mac, ipShield);
    delay(1000);
    Serial.println(F("Test de la partie 10"));
}

void loop() {
    {
        Rovio temp(client, ipRovio);
        Serial.print(F("Batterie : "));
        Serial.println(temp.lirebatterie());
    }                     // destruction de temp ici
    rovio.retourbase();
    delay(20000);
    delay(3000);
}
