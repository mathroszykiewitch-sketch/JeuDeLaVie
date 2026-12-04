#include "Grille.hpp"

#include "Vivant.hpp"
#include "Mort.hpp"
#include "Regle.hpp"

#include <memory>
#include <stdexcept>


Grille::Grille(int m, int n) {
    this->m = m;
    this->n = n;

    if (m <= 0 || n <= 0) {
        throw std::invalid_argument(
            "Les dimensions de la grille doivent etre positives."
        );
    }

    matrice.reserve(m);
    tamponMatrice.reserve(m);

    for (int i = 0; i < m; ++i) {

        matrice.emplace_back();
        tamponMatrice.emplace_back();

        matrice[i].reserve(n);
        tamponMatrice[i].reserve(n);

        for (int j = 0; j < n; ++j) {

            matrice[i].emplace_back(
                i,
                j,
                std::make_unique<Mort>()
            );

            tamponMatrice[i].emplace_back(
                i,
                j,
                std::make_unique<Mort>()
            );
        }
    }
}


int Grille::getM() const {
    return m;
}


int Grille::getN() const {
    return n;
}


Cellule& Grille::getCellule(int i, int j) {
    return matrice.at(i).at(j);
}


const Cellule& Grille::getCellule(int i, int j) const {
    return matrice.at(i).at(j);
}


int Grille::compterVoisinsVivants(int i, int j) const {

    int count = 0;

    for (int di = -1; di <= 1; ++di) {

        for (int dj = -1; dj <= 1; ++dj) {

            if (di == 0 && dj == 0) {
                continue;
            }

            int ni = (i + di + m) % m;
            int nj = (j + dj + n) % n;

            if (matrice[ni][nj].estVivante()) {
                count++;
            }
        }
    }

    return count;
}


bool Grille::preparerTour(Regle& regle) {

    // Copie des états actuels dans le tampon.
    for (int i = 0; i < m; ++i) {

        for (int j = 0; j < n; ++j) {

            bool vivante = matrice[i][j].estVivante();

            if (vivante) {
                tamponMatrice[i][j].setEtat(
                    std::make_unique<Vivant>()
                );
            }
            else {
                tamponMatrice[i][j].setEtat(
                    std::make_unique<Mort>()
                );
            }
        }
    }

    // Calcul des états futurs.
    for (int i = 0; i < m; ++i) {

        for (int j = 0; j < n; ++j) {

            tamponMatrice[i][j].verifierEtat(
                *this,
                i,
                j,
                regle
            );
        }
    }

    // Détection des changements.
    for (int i = 0; i < m; ++i) {

        for (int j = 0; j < n; ++j) {

            if (
                matrice[i][j].estVivante() !=
                tamponMatrice[i][j].estVivante()
            ) {
                return true;
            }
        }
    }

    return false;
}


void Grille::appliquerMiseAJour() {

    for (int i = 0; i < m; ++i) {

        for (int j = 0; j < n; ++j) {

            bool vivante = tamponMatrice[i][j].estVivante();

            if (vivante) {
                matrice[i][j].setEtat(
                    std::make_unique<Vivant>()
                );
            }
            else {
                matrice[i][j].setEtat(
                    std::make_unique<Mort>()
                );
            }
        }
    }
}