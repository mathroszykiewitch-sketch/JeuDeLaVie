//Inclusion des fichiers
#include "Cellule.hpp"
#include "Grille.hpp"
#include "Regle.hpp"

#include <utility>

Cellule::Cellule(int i, int j, std::unique_ptr<Etat> initialEtat) {
    this->i = i; //initialisation de la ligne
    this->j = j;//initialisation de la colonne
    this->etat = (std::move(initialEtat)); //initialisation etat
}

//Retourne la coordonnée de la ligne
int Cellule::getI() const {
    return i;
}

//Retourne la coordonée de la colonne
int Cellule::getJ() const {
    return j;
}

//Modifie l'état d'une cellule
void Cellule::setEtat(std::unique_ptr<Etat> nouvelEtat) {
    etat = std::move(nouvelEtat); // Remplace l'ancien état  via le unique_ptr
}

//Retourne un pointeur vers l'état
Etat* Cellule::getEtat() const {
    return etat.get();
}

//Indique l'état de la cellule
bool Cellule::estVivante() const {
    // Si l'état existe, on appelle sa méthode, sinon par défaut faux
    return etat ? etat->estVivant() : false;
}

//Vérifie état suivant de la cellule
void Cellule::verifierEtat(const Grille& grille, int i, int j, Regle& regle) {
    if (etat) {
        // Etat actuel décide de l'éolution en fonction des paramètres suivants
        etat->verifier(*this, grille, i, j, regle);
    }
}
