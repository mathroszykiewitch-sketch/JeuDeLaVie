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

    // Vérification des règles du jeu
    if (!this->regle) {
        throw std::invalid_argument("La regle du jeu ne peut pas etre nulle.");
    }

    // Vérification des itérations max
    if (this->t_max <= 0) {
        throw std::invalid_argument("Le nombre maximal d'iterations doit etre positif.");
    }
}

// Getteur 
Grille& Jeu::getGrille() {
    return grille; // Référence modifiable vers la grille du jeu
}

const Grille& Jeu::getGrille() const {
    return grille; // Référence constante vers la grille
}

// Indique si la simulation s'arrête
// Si matrice stable ou si t_max atteint
bool Jeu::estTermine() const {
    return t == t_max || stable;
}

// Indique si la grille est stable
bool Jeu::estStable() const {
    return stable;
}

// Getteurs pour les itérations
int Jeu::getIteration() const {
    return t;
}

// Execution d'une génération du jeu
void Jeu::executerTour() {

    // Empêche évolution 
    if (estTermine()) {
        return;
    }

    // Calcule la prochaine génération dans le tampon
    bool changement = grille.preparerTour(*regle);

    // Application des modifications
    grille.appliquerMiseAJour();

    t++; // t+1

    // Si aucun changement -> matrice stable
    if (!changement) {
        stable = true;
    }
}