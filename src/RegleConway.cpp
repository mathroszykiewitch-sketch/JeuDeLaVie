#include "RegleConway.hpp"

bool RegleConway::doitVivre(bool estActuellementVivante, int nbVoisins) const {
    if (estActuellementVivante) {
        // Règle de survie : une cellule vivante reste vivante si elle a 2 ou 3 voisins
        return (nbVoisins == 2 || nbVoisins == 3);
    } else {
        // Règle de naissance : une cellule morte redevient vivante si elle a exactement 3 voisins
        return (nbVoisins == 3);
    }
}