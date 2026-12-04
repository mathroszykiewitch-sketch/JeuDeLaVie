#ifndef REGLE_CONWAY_HPP
#define REGLE_CONWAY_HPP

// Inclusion
#include "Regle.hpp"

// Classe héritant de Regle
class RegleConway : public Regle {
public:
    bool doitVivre(bool estActuellementVivante, int nbVoisins) const override;
};

#endif