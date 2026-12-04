#include "Fichier.hpp"

#include "Grille.hpp"
#include "Cellule.hpp"
#include "Vivant.hpp"
#include "Mort.hpp"

#include <fstream>
#include <iostream>
#include <vector>
#include <memory>

bool GestionFichier::chargerGrille(Grille& grille, const std::string& chemin) {

    std::ifstream fichier(chemin);

    if (!fichier.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir le fichier : "
                  << chemin << std::endl;
        return false;
    }

    int lignes;
    int colonnes;

    // Lecture des dimensions.
    if (!(fichier >> lignes >> colonnes)) {
        std::cerr << "Erreur : dimensions illisibles." << std::endl;
        return false;
    }

    // Vérification des dimensions.
    if (lignes != grille.getM() || colonnes != grille.getN() || lignes <= 0 || colonnes <= 0) {

        std::cerr << "Erreur : dimensions incompatibles." << std::endl;
        return false;
    }

    // Lecture temporaire pour éviter de modifier la grille
    // si le fichier contient des données incorrectes.
    std::vector<std::vector<int>> donnees(
        lignes,
        std::vector<int>(colonnes)
    );

    for (int i = 0; i < lignes; ++i) {
        for (int j = 0; j < colonnes; ++j) {

            if (!(fichier >> donnees[i][j])) {
                std::cerr << "Erreur : données incomplètes." << std::endl;
                return false;
            }

            if (donnees[i][j] != 0 && donnees[i][j] != 1) {
                std::cerr << "Erreur : état de cellule invalide."
                          << std::endl;
                return false;
            }
        }
    }

    // Vérification de l'absence de données supplémentaires.
    std::string elementSupplementaire;

    if (fichier >> elementSupplementaire) {
        std::cerr << "Erreur : données supplémentaires dans le fichier."
                  << std::endl;
        return false;
    }

    // Application des données uniquement après validation complète.
    for (int i = 0; i < lignes; ++i) {
        for (int j = 0; j < colonnes; ++j) {

            if (donnees[i][j] == 1) {
                grille.getCellule(i, j).setEtat(
                    std::make_unique<Vivant>()
                );
            }
            else {
                grille.getCellule(i, j).setEtat(
                    std::make_unique<Mort>()
                );
            }
        }
    }

    std::cout << "Grille chargee avec succes." << std::endl;

    return true;
}


bool GestionFichier::sauvegarderGrille(const Grille& grille, const std::string& chemin) {

    std::ofstream fichier(chemin);

    if (!fichier.is_open()) {
        std::cerr << "Erreur : impossible de sauvegarder "
                  << chemin << std::endl;
        return false;
    }

    // Écriture des dimensions.
    fichier << grille.getM() << " "
            << grille.getN() << "\n";

    // Écriture de la matrice.
    for (int i = 0; i < grille.getM(); ++i) {

        for (int j = 0; j < grille.getN(); ++j) {

            fichier << (
                grille.getCellule(i, j).estVivante() ? 1 : 0
            ) << " ";
        }

        fichier << "\n";
    }

    fichier.close();

    if (!fichier) {
        std::cerr << "Erreur pendant l'ecriture du fichier."
                  << std::endl;
        return false;
    }

    return true;
}


bool GestionFichier::creerDossier( const std::filesystem::path& chemin) {

    std::error_code erreur;

    std::filesystem::create_directories(chemin, erreur);

    if (erreur) {
        std::cerr << "Erreur lors de la creation du dossier : "
                  << erreur.message() << std::endl;
        return false;
    }

    return true;
}