#ifndef VIVANT_HPP
#define VIVANT_HPP

#include "Etat.hpp"

class Vivant : public Etat {
public:
    void verifier(Cellule& cellule, const Grille& grille, int i, int j, Regle& regle) override;
    bool estVivant() const override;
};

#endif