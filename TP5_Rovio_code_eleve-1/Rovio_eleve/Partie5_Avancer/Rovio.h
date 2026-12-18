#ifndef ROVIO_H
#define ROVIO_H

#include <Arduino.h>
#include <Ethernet.h>

class Rovio {
  public:
    Rovio(EthernetClient& client, const IPAddress& ip);
    ~Rovio();
    bool avancer();
    bool reculer();
    bool gauche();
    bool droite();
    bool arreter();
    bool retourbase();
    void setvitesse(int vitesse);
    int  lirebatterie();
  private:
    // à compléter : les 3 attributs
    // à compléter : prototypes de deplacer() et envoyer()
};

#endif
