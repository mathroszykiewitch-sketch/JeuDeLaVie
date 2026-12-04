//Inclusion des classes
#include "Mort.hpp"
#include "Cellule.hpp"
#include "Grille.hpp"
#include "Regle.hpp"
#include "Vivant.hpp"

#include <memory>

//Indique si une cellule est vivante
bool Mort::estVivant() const {
    return false;
}

//Vérifie si une cellule morte doit naitre ou rester morte
void Mort::verifier(Cellule& cellule, const Grille& grille, int i, int j, Regle& regle) {
    int nbVoisins = grille.compterVoisinsVivants(i, j); //Comptage des voisins vivants
    bool nait = regle.doitVivre(false, nbVoisins); //Application de la règle

    if (nait) {
        cellule.setEtat(std::make_unique<Vivant>());; //Changement d'état si la règle dit de naitre
    }
}



