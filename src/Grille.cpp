// Inclusion
#include "Grille.hpp"

#include "Vivant.hpp"
#include "Mort.hpp"
#include "Regle.hpp"

#include <memory>
#include <stdexcept>

// Constructeur
Grille::Grille(int m, int n) {
    this->m = m;
    this->n = n;

    // Vérification des règles
    if (m <= 0 || n <= 0) {
        throw std::invalid_argument("Les dimensions de la grille doivent etre positives.");
    }

    // Allocation d'un espace mémoire
    matrice.reserve(m);
    tamponMatrice.reserve(m);

    for (int i = 0; i < m; ++i) {

        // Ajout d'un vector vide
        matrice.emplace_back();
        tamponMatrice.emplace_back();

        // Allocation de mémoire
        matrice[i].reserve(n);
        tamponMatrice[i].reserve(n);

        for (int j = 0; j < n; ++j) {

            // Transmissions des paramètres au vector
            matrice[i].emplace_back(i, j, std::make_unique<Mort>());
            tamponMatrice[i].emplace_back(i, j, std::make_unique<Mort>());
        }
    }
}

// Getters des dimensions de la matrice
int Grille::getM() const {
    return m;
}

int Grille::getN() const {
    return n;
}

//Retourne une référence modifiable
Cellule& Grille::getCellule(int i, int j) {
    return matrice.at(i).at(j);
}

// Retourne une référence non modifiable
const Cellule& Grille::getCellule(int i, int j) const {
    return matrice.at(i).at(j);
}

// Méthode comptant les voisins vivants
int Grille::compterVoisinsVivants(int i, int j) const {

    int count = 0;

    // di et dj sont les déplacements selon i et j dans le tableau
    // On donne - 1 la ligne ou colonne précédente, 0 la ligne ou colonne de la cellule, 1 la ligne ou la colonne suivante
    // On enlève ensuite la cellule [0,0] cellule principale
    for (int di = -1; di <= 1; ++di) {

        for (int dj = -1; dj <= 1; ++dj) {

            if (di == 0 && dj == 0) {
                continue;
            }

            int ligne = i + di;
            int colonne = j + dj;

            if (ligne >= 0 && ligne < m && colonne >= 0 && colonne < n) {

                if (matrice[ligne][colonne].estVivante()) {
                    count++;
                }
            }
        }
    }
    return count;
}

// Calclul de l'état suivant de la matrice sans modifier la matrice d'origine
bool Grille::preparerTour(Regle& regle) {

    // Copie des états actuels dans le tampon
    for (int i = 0; i < m; ++i) {

        for (int j = 0; j < n; ++j) {

            bool vivante = matrice[i][j].estVivante();

            if (vivante) {
                tamponMatrice[i][j].setEtat(std::make_unique<Vivant>());
            }
            else {
                tamponMatrice[i][j].setEtat(std::make_unique<Mort>());
            }
        }
    }

    // Calcul des états futurs
    for (int i = 0; i < m; ++i) {

        for (int j = 0; j < n; ++j) {
            tamponMatrice[i][j].verifierEtat(*this, i, j, regle);
        }
    }

    // Détection des changements
    for (int i = 0; i < m; ++i) {

        for (int j = 0; j < n; ++j) {

            if (matrice[i][j].estVivante() != tamponMatrice[i][j].estVivante()) {
                return true;
            }
        }
    }
    return false;
}

// Appliquer les modifications faites dans la matrice tampon à notre matrice
void Grille::appliquerMiseAJour() {

    for (int i = 0; i < m; ++i) {

        for (int j = 0; j < n; ++j) {

            bool vivante = tamponMatrice[i][j].estVivante();

            if (vivante) {
                matrice[i][j].setEtat(std::make_unique<Vivant>());
            }
            else {
                matrice[i][j].setEtat(std::make_unique<Mort>());
            }
        }
    }
}