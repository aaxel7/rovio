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
    bool deplacer(int sens);
    bool envoyer(const String& commande);
    EthernetClient _client;;
    IPAddress _ip;
    int _vitesse;
};

#endif
