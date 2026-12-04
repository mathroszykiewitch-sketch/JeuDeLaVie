// Inclusion
#include "Mort.hpp"
#include "Cellule.hpp"
#include "Grille.hpp"
#include "Regle.hpp"
#include "Vivant.hpp"

#include <memory>

// Indique si une cellule est morte
bool Mort::estVivant() const {
    return false;
}

// Vérifie si une cellule doit naitre 
void Mort::verifier(Cellule& cellule, const Grille& grille, int i, int j, Regle& regle) {
    int nbVoisins = grille.compterVoisinsVivants(i, j); 
    bool nait = regle.doitVivre(false, nbVoisins); 

    if (nait) {
        cellule.setEtat(std::make_unique<Vivant>());; 
    }
}



