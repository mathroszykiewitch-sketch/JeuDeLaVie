#include "Cellule.hpp"

Cellule::Cellule(int pi, int pj, Etat* initialEtat) 
    : i(pi), j(pj), etat(initialEtat) {}

int Cellule::getI() const {
    return i;
}

int Cellule::getJ() const {
    return j;
}

void Cellule::setEtat(Etat* nouvelEtat) {
    etat.reset(nouvelEtat); // Remplace l'ancien état proprement via le unique_ptr
}

Etat* Cellule::getEtat() const {
    return etat.get();
}

bool Cellule::estVivante() const {
    // Si l'état existe, on appelle sa méthode, sinon par défaut faux
    return etat ? etat->estVivant() : false;
}

void Cellule::verifierEtat(const Grille& grille, int i, int j, Regle& regle) {
    if (etat) {
        // Délégation au patron State
        etat->verifier(*this, grille, i, j, regle);
    }
}