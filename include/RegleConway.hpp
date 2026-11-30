#ifndef REGLE_CONWAY_HPP
#define REGLE_CONWAY_HPP

#include "Regle.hpp"

class RegleConway : public Regle {
public:
    bool doitVivre(bool estActuellementVivant, int nbVoisins) const override;
};

#endif // REGLE_CONWAY_HPP