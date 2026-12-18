#include "Rovio.h"

Rovio::Rovio(EthernetClient& client, const IPAddress& ip)
    : _client(client), _ip(ip), _vitesse(5)
{
}

Rovio::~Rovio() {
    if (_client.connected()) {
        _client.stop();
    }
}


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
        return true;
    } else {
        Serial.println("Rovio injoignable");
        return false;
    }
}

bool Rovio::deplacer(int sens) {
    String url = "/rev.cgi?Cmd=nav&action=18&drive=" + String(sens) + "&speed=" + String(_vitesse);
    bool succes = envoyer(url);

    while (_client.available()) {
        Serial.print((char)_client.read());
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
    return deplacer(3);
}

bool Rovio::droite() {
    return deplacer(4);
}

bool Rovio::arreter() {
    return deplacer(0);
}

bool Rovio::retourbase() {
    bool succes = envoyer("/rev.cgi?Cmd=nav&action=13");
    _client.stop();
    return succes;
}

void Rovio::setvitesse(int vitesse) {
    if (vitesse<1 or vitesse>10) {
        Serial.println("Vitesse: Invalide");
    } else {
        _vitesse = vitesse;
    }
}

int Rovio::lirebatterie() {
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

    int index = reponse.indexOf("battery=");
    if (index != -1) {
        String valStr = reponse.substring(index + 8);
        return valStr.toInt();
    }

    return -1;
}
