#ifndef VIVANT_HPP
#define VIVANT_HPP

// Inclusion
#include "Etat.hpp"

// Classe héritant d'Etat
class Vivant : public Etat {
public:
    bool estVivant() const override; 
    void verifier(Cellule& cellule, const Grille& grille, int i, int j, Regle& regle) override;
};

#endif 
