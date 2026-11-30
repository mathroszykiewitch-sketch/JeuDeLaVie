#ifndef MORT_HPP
#define MORT_HPP

#include "Etat.hpp"

class Mort : public Etat {
public:
    void verifier(Cellule& cellule, const Grille& grille, int i, int j, Regle& regle) override;
    bool estVivant() const override;
};

#endif