#include "Jeu.hpp"
#include "Vivant.hpp"
#include "Mort.hpp"
#include <fstream>
#include <iostream>
#include <thread>
#include <chrono>

Jeu::Jeu(int m, int n, std::unique_ptr<Regle> regleInitiale, int maxIter)
    : grille(m, n), regle(std::move(regleInitiale)), t(0), t_max(maxIter) {}

const Grille& Jeu::getGrille() const {
    return grille;
}

bool Jeu::estTermine() const {
    return t >= t_max;
}

void Jeu::chargerGrille(const std::string& cheminFichier) {
    std::ifstream fichier(cheminFichier);
    if (fichier.is_open()) {
        int m, n;
        fichier >> m >> n;
        for (int i = 0; i < m && i < grille.getM(); ++i) {
            for (int j = 0; j < n && j < grille.getN(); ++j) {
                int etatVal;
                fichier >> etatVal;
                if (etatVal == 1) {
                    grille.getCellule(i, j).setEtat(new Vivant());
                } else {
                    grille.getCellule(i, j).setEtat(new Mort());
                }
            }
        }
        fichier.close();
    } else {
        std::cerr << "Erreur d'ouverture du fichier de configuration !" << std::endl;
    }
}

void Jeu::executerTour() {
    grille.preparerTour();

    // Évaluation de chaque cellule en utilisant le tampon et la règle
    for (int i = 0; i < grille.getM(); ++i) {
        for (int j = 0; j < grille.getN(); ++j) {
            // On évalue à partir de la grille principale, et on modifie le résultat
            grille.getCellule(i, j).verifierEtat(grille, i, j, *regle);
        }
    }

    grille.appliquerMiseAJour();
    t++;
}

void Jeu::executerModeConsole(const std::string& dossierSortie) {
    while (!estTermine()) {
        std::string cheminFichier = dossierSortie + "/generation_" + std::to_string(t) + ".txt";
        grille.sauvegarder(cheminFichier);
        executerTour();
        std::cout << "Tour " << t << " exécuté et sauvegardé." << std::endl;
    }
}

void Jeu::executerModeGraphique() {
    // Structure de base pour la boucle SFML (à intégrer avec sf::RenderWindow)
    std::cout << "Lancement du mode graphique SFML..." << std::endl;
    // La boucle de rendu s'appuiera sur :
    // while (window.isOpen()) { ... executerTour(); window.draw(...); }
}