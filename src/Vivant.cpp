//Inclusion des classes
#include "Vivant.hpp"
#include "Cellule.hpp"
#include "Grille.hpp"
#include "Regle.hpp"
#include "Mort.hpp"

#include <memory>

//Indique si la cellule est vivante
bool Vivant::estVivant() const {
    return true;
}

//Vérifie si une cellule survit
void Vivant::verifier(Cellule& cellule, const Grille& grille, int i, int j, Regle& regle) {
    int nbVoisins = grille.compterVoisinsVivants(i, j); //Comptage des voisins vivants
    bool survit = regle.doitVivre(true, nbVoisins); //Application de la règle

    if (!survit) {
        cellule.setEtat(std::make_unique<Mort>()); //si la règle ne doit pas survivre alors elle meurt
    }
}

