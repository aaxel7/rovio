#include "Rovio.h"

Rovio::Rovio(EthernetClient& client, const IPAddress& ip)
    :_client(client),_ip(ip)
{
    // corps vide
}

Rovio::~Rovio() {
    // à compléter
}

// Ouvre la connexion et envoie la requête. La connexion reste ouverte.
bool Rovio::envoyer(const String& commande) {
    String requette;
    requette += "GET /rev.cgi?Cmd=nav&action=18&speed=";
    requette += String(_vitesse);
    requette += "&drive=";
    requette += commande;
    requette += " HTTP/1.1\r\n\r\n";
    if (_client.connect(_ip, 80)) {
        _client.println(requette);
	    delay(100);
        
	    while (_client.available()) {
                Serial.print((char)_client.read());   // réponse du Rovio
            }
    } else {
        Serial.println("Rovio injoignable");
    }
    return false;
}

bool Rovio::deplacer(int sens) {
        envoyer(String(sens));
        _client.stop();


    return false;
}

bool Rovio::avancer() {
    deplacer(1);
    return false;   // à compléter
}

bool Rovio::reculer() {
    deplacer(2);
    return false;   // à compléter
}

bool Rovio::gauche() {
    deplacer(3);
    return false;   // à compléter
}

bool Rovio::droite() {
    deplacer(4);
    return false;   // à compléter
}

bool Rovio::arreter() {
    deplacer(0);
    return false;   // à compléter
}

bool Rovio::retourbase() {
    // à compléter
    return false;
}

void Rovio::setvitesse(int vitesse) {
    _vitesse = vitesse;
    // à compléter
}

// Renvoie le niveau de batterie, ou -1 en cas d'échec
int Rovio::lirebatterie() {
    // à compléter
    return -1;
}
