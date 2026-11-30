#include "Vivant.hpp"
#include "Cellule.hpp"
#include "Grille.hpp"
#include "Regle.hpp"
#include "Mort.hpp"

bool Vivant::estVivant() const {
    return true;
}

void Vivant::verifier(Cellule& cellule, const Grille& grille, int i, int j, Regle& regle) {
    int nbVoisins = grille.compterVoisinsVivants(i, j);
    bool survit = regle.doitVivre(true, nbVoisins);

    if (!survit) {
        cellule.setEtat(new Mort());
    }
}