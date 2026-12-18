#include "Rovio.h"

Rovio::Rovio(EthernetClient& client, const IPAddress& ip)
    : _client(client), _ip(ip), _vitesse(5) // Vitesse par défaut (entre 1 et 10)
{
}

Rovio::~Rovio() {
    if (_client.connected()) {
        _client.stop();
    }
}

// Ouvre la connexion et envoie la requête. La connexion reste ouverte.
bool Rovio::envoyer(const String& commande) {
    if (_client.connect(_ip, 80)) {
        _client.print("GET ");
        _client.print(commande);
        _client.println(" HTTP/1.1");
        _client.print("Host: ");
        _client.println(_ip);
        _client.println("Connection: close");
        _client.println();

        delay(100);
        return true; // Succès de l'envoi
    } else {
        Serial.println("Rovio injoignable");
        return false; // Échec
    }
}

bool Rovio::deplacer(int sens) {
    String url = "/rev.cgi?Cmd=nav&action=18&drive=" + String(sens) + "&speed=" + String(_vitesse);
    bool succes = envoyer(url);

    while (_client.available()) {
        Serial.print((char)_client.read()); // Affiche la réponse du Rovio
    }
    _client.stop();

    return succes;
}

bool Rovio::avancer() {
    return deplacer(1);
}

bool Rovio::reculer() {
    return deplacer(2);
}

bool Rovio::gauche() {
    return deplacer(3); // Ou 5 pour rotation gauche sur place selon le modèle
}

bool Rovio::droite() {
    return deplacer(4); // Ou 6 pour rotation droite sur place
}

bool Rovio::arreter() {
    return deplacer(0);
}

bool Rovio::retourbase() {
    // action=13 correspond à GoHome dans l'API Rovio
    bool succes = envoyer("/rev.cgi?Cmd=nav&action=13");
    _client.stop();
    return succes;
}

void Rovio::setvitesse(int vitesse) {
    // La vitesse du Rovio est comprise entre 1 (rapide) et 10 (lent)
    if (vitesse < 1) {
        Serial.println("Vitesse trop basse");
    } else if (vitesse > 10) {
        Serial.println("Vitesse trop haute");
    } else {
        _vitesse = vitesse;
    }
}

// Renvoie le niveau de batterie, ou -1 en cas d'échec
int Rovio::lirebatterie() {
    // action=1 renvoie le rapport d'état complet (incluant "battery=XXX")
    if (!envoyer("/rev.cgi?Cmd=nav&action=1")) {
        return -1;
    }

    String reponse = "";
    unsigned long timeout = millis();
    while (_client.connected() && millis() - timeout < 1000) {
        while (_client.available()) {
            char c = _client.read();
            reponse += c;
        }
    }
    _client.stop();

    // Recherche de la chaîne "battery=" dans la réponse HTTP
    int index = reponse.indexOf("battery=");
    if (index != -1) {
        String valStr = reponse.substring(index + 8); // 8 = longueur de "battery="
        return valStr.toInt(); // Extrait l'entier correspondant au niveau
    }

    return -1;
}
