#ifndef REGLE_HPP
#define REGLE_HPP

// Classe abstraite permettant de créer les règles du jeu
class Regle {
public:
    virtual ~Regle() = default; // Destructeur virtuel
    virtual bool doitVivre(bool estActuellementVivante, int nbVoisins) const = 0; // Détermine une règle
};

#endif
