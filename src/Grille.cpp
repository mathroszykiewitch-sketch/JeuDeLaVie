#include "Grille.hpp"
#include "Vivant.hpp"
#include "Mort.hpp"
#include <fstream>
#include <iostream>

Grille::Grille(int lignes, int colonnes) : m(lignes), n(colonnes) {
    matrice.resize(m);
    tamponMatrice.resize(m);
    for (int i = 0; i < m; ++i) {
        matrice[i].reserve(n);
        tamponMatrice[i].reserve(n);
        for (int j = 0; j < n; ++j) {
            matrice[i].emplace_back(i, j, new Mort());
            tamponMatrice[i].emplace_back(i, j, new Mort());
        }
    }
}

int Grille::getM() const { return m; }
int Grille::getN() const { return n; }

Cellule& Grille::getCellule(int i, int j) {
    return matrice[i][j];
}

const Cellule& Grille::getCellule(int i, int j) const {
    return matrice[i][j];
}

int Grille::compterVoisinsVivants(int i, int j) const {
    int count = 0;
    for (int di = -1; di <= 1; ++di) {
        for (int dj = -1; dj <= 1; ++dj) {
            if (di == 0 && dj == 0) continue;

            int ni = (i + di + m) % m;
            int nj = (j + dj + n) % n;

            if (matrice[ni][nj].estVivante()) {
                count++;
            }
        }
    }
    return count;
}

void Grille::preparerTour() {
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            bool vivante = matrice[i][j].estVivante();
            // Cast explicite vers Etat* pour l'opérateur ternaire
            tamponMatrice[i][j].setEtat(vivante ? static_cast<Etat*>(new Vivant()) : static_cast<Etat*>(new Mort()));
        }
    }
}

void Grille::appliquerMiseAJour() {
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            bool vivanteTampon = tamponMatrice[i][j].estVivante();
            // Cast explicite vers Etat* pour l'opérateur ternaire
            matrice[i][j].setEtat(vivanteTampon ? static_cast<Etat*>(new Vivant()) : static_cast<Etat*>(new Mort()));
        }
    }
}

void Grille::sauvegarder(const std::string& chemin) const {
    std::ofstream fichier(chemin);
    if (fichier.is_open()) {
        fichier << m << " " << n << "\n";
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                fichier << (matrice[i][j].estVivante() ? "1" : "0") << " ";
            }
            fichier << "\n";
        }
        fichier.close();
    }
}