// Inclusion
#include "Vivant.hpp"
#include "Cellule.hpp"
#include "Grille.hpp"
#include "Regle.hpp"
#include "Mort.hpp"

#include <memory>

//Indique si la cellule est bien vivante
bool Vivant::estVivant() const {
    return true;
}

// Vérifie si une cellule survit par rapport aux règles
void Vivant::verifier(Cellule& cellule, const Grille& grille, int i, int j, Regle& regle) {
    int nbVoisins = grille.compterVoisinsVivants(i, j); 
    bool survit = regle.doitVivre(true, nbVoisins); 

    if (!survit) {
        cellule.setEtat(std::make_unique<Mort>()); 
    }
}

