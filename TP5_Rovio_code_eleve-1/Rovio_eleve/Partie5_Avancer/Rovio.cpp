#include "Rovio.h"

Rovio::Rovio(EthernetClient& client, const IPAddress& ip)
    : /* à compléter : liste d'initialisation */
{
    // corps vide
}

Rovio::~Rovio() {
    // à compléter
}

// Ouvre la connexion et envoie la requête. La connexion reste ouverte.
bool Rovio::envoyer(const String& commande) {
    // à compléter
    return false;
}

bool Rovio::deplacer(int sens) {
    // à compléter
    return false;
}

bool Rovio::avancer() {
    return false;   // à compléter
}

bool Rovio::reculer() {
    return false;   // à compléter
}

bool Rovio::gauche() {
    return false;   // à compléter
}

bool Rovio::droite() {
    return false;   // à compléter
}

bool Rovio::arreter() {
    return false;   // à compléter
}

bool Rovio::retourbase() {
    // à compléter
    return false;
}

void Rovio::setvitesse(int vitesse) {
    // à compléter
}

// Renvoie le niveau de batterie, ou -1 en cas d'échec
int Rovio::lirebatterie() {
    // à compléter
    return -1;
}
