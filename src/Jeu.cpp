// Inclusion
#include "Jeu.hpp"

#include <stdexcept>
#include <utility>

// Constructeur du jeu
Jeu::Jeu(int m, int n, std::unique_ptr<Regle> regleInitiale, int t_max) : grille(m, n)  {
    this->regle = std::move(regleInitiale);
    this->t = 0;
    this->t_max = t_max;
    this->stable = false;

    if (!this->regle) {
        throw std::invalid_argument("La regle du jeu ne peut pas etre nulle.");
    }

    if (this->t_max <= 0) {
        throw std::invalid_argument("Le nombre maximal d'iterations doit etre positif.");
    }
}

// Getteur 
Grille& Jeu::getGrille() {
    return grille;
}

const Grille& Jeu::getGrille() const {
    return grille;
}

// Indique les etats du jeu
bool Jeu::estTermine() const {
    return t == t_max || stable;
}

bool Jeu::estStable() const {
    return stable;
}

// Getteurs pour les itérations
int Jeu::getIteration() const {
    return t;
}

// Execution du jeu
void Jeu::executerTour() {

    if (estTermine()) {
        return;
    }

    bool changement = grille.preparerTour(*regle);

    grille.appliquerMiseAJour();

    t++;

    if (!changement) {
        stable = true;
    }
}