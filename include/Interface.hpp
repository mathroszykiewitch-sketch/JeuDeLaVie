#ifndef INTERFACE_HPP
#define INTERFACE_HPP

// Classe abstraite gérant l'interface
class Interface {
public:
    virtual ~Interface() = default; // Destructeur
    virtual void lancer() = 0; // Affichage
};

#endif