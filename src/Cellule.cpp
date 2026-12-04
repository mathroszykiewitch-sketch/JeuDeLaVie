// Inclusions
#include "Cellule.hpp"
#include "Grille.hpp"
#include "Regle.hpp"

#include <utility>

// Initialisation du constructeur
Cellule::Cellule(int i, int j, std::unique_ptr<Etat> initialEtat) {
    this->i = i; // ligne
    this->j = j; // colonne
    this->etat = (std::move(initialEtat)); 
}

// Retourne la coordonnée de la ligne
int Cellule::getI() const {
    return i;
}

// Retourne la coordonée de la colonne
int Cellule::getJ() const {
    return j;
}

// Modifie l'état d'une cellule
void Cellule::setEtat(std::unique_ptr<Etat> nouvelEtat) {
    etat = std::move(nouvelEtat); 
}

// Retourne un pointeur vers l'état actuel
Etat* Cellule::getEtat() const {
    return etat.get();
}

// Indique l'état de la cellule
bool Cellule::estVivante() const {
    if (etat) {
        return etat->estVivant();
    }
    else if (!etat) {
        return false;
    }
    return true;
}

//Vérifie l'état suivant de la cellule en fonction de l'état actuel 
void Cellule::verifierEtat(const Grille& grille, int i, int j, Regle& regle) {
    if (etat) {
        etat->verifier(*this, grille, i, j, regle);
    }
}
