#ifndef REGLE_CONWAY_HPP
#define REGLE_CONWAY_HPP

//Inclusion de la classe mère
#include "Regle.hpp"

//La classe hérite de sa classe mère Regle
class RegleConway : public Regle {
public:
    //Redéfinition de la classe méthode
    bool doitVivre(bool estActuellementVivante, int nbVoisins) const override;
};

#endif // REGLE_CONWAY_HPP