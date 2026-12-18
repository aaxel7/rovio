#include <SPI.h>
#include <Ethernet.h>

byte mac[] = { 0x90, 0xA2, 0xDA, 0x00, 0x80, 0x52 };  // à remplacer
IPAddress ipShield(192, 168, 0, 50);                  // à adapter
IPAddress serveur(192, 168, 0, 10);                   // Rovio : 10 ou 20

EthernetClient client;

void setup() {
    Serial.begin(9600);
    Ethernet.begin(mac, ipShield);
    delay(1000);
}

void loop() {
    if (client.connect(serveur, 80)) {
        client.println("GET /rev.cgi?Cmd=nav&action=18&drive=1&speed=5 HTTP/1.0");
        client.println();          // ligne vide : fin de la requête
        delay(100);
        while (client.available()) {
            Serial.print((char)client.read());   // réponse du Rovio
        }
    }
    client.stop();
    delay(3000);
}
