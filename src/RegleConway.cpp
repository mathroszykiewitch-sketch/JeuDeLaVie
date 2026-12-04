// Inclusion
#include "RegleConway.hpp"

// Determine l'état de la cellule
bool RegleConway::doitVivre(bool estActuellementVivante, int nbVoisins) const {

    if (estActuellementVivante) {
        return (nbVoisins == 2 || nbVoisins == 3);
    } else {
        return (nbVoisins == 3);
    }
}

