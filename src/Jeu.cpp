#include "Jeu.hpp"

#include <stdexcept>
#include <utility>


Jeu::Jeu(int m, int n, std::unique_ptr<Regle> regleInitiale, int t_max)
    : grille(m, n),
      regle(std::move(regleInitiale)),
      t(0),
      t_max(t_max),
      stable(false) {

    if (!regle) {
        throw std::invalid_argument(
            "La regle du jeu ne peut pas etre nulle."
        );
    }

    if (t_max <= 0) {
        throw std::invalid_argument(
            "Le nombre maximal d'iterations doit etre positif."
        );
    }
}


Grille& Jeu::getGrille() {
    return grille;
}


const Grille& Jeu::getGrille() const {
    return grille;
}


bool Jeu::estTermine() const {

    return t >= t_max || stable;
}


bool Jeu::estStable() const {
    return stable;
}


int Jeu::getIteration() const {
    return t;
}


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