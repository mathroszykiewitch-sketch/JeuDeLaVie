// Inclusions
#include "Fichier.hpp"

#include "Grille.hpp"
#include "Cellule.hpp"
#include "Vivant.hpp"
#include "Mort.hpp"

#include <fstream>
#include <iostream>
#include <vector>
#include <memory>

// Charge la grille
bool GestionFichier::chargerGrille(Grille& grille, const std::string& chemin) {

    // Ouverture du fichier en lecture
    std::ifstream fichier(chemin);

    // Verifie que le fichier est ouvert
    if (!fichier.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir le fichier : "<< chemin << std::endl;
        return false;
    }

    int l; // lignes
    int c; // colonnes

    // Lecture des dimensions du fichier (début du fichier)
    if (!(fichier >> l >> c)) {
        std::cerr << "Erreur : dimensions illisibles." << std::endl;
        return false;
    }

    // Vérifie que les dimensions sont correctes
    if (l != grille.getM() || c != grille.getN() || l <= 0 || c <= 0) {
        std::cerr << "Erreur : dimensions incompatibles." << std::endl;
        return false;
    }

    // Création d'un tableau pour lire les valeurs afin de les vérifiées
    std::vector<std::vector<int>> donnees(l, std::vector<int>(c));

    for (int i = 0; i < l; ++i) {
        for (int j = 0; j < c; ++j) {

            // Vérifie qu'il ne manque pas de valeurs
            if (!(fichier >> donnees[i][j])) {
                std::cerr << "Erreur : données incomplètes." << std::endl;
                return false;
            }

            // Vérifie que les cellules sont soit 0 ou 1
            if (donnees[i][j] != 0 && donnees[i][j] != 1) {
                std::cerr << "Erreur : état de cellule invalide."<< std::endl;
                return false;
            }
        }
    }

    // Vérifie si rien n'est en plus
    std::string elementSupplementaire;
    if (fichier >> elementSupplementaire) {
        std::cerr << "Erreur : données supplémentaires dans le fichier."<< std::endl;
        return false;
    }

    // On attribue pour chaque cellule Vivant ou Mort en fonction de sa valeur
    for (int i = 0; i < l; ++i) {
        for (int j = 0; j < c; ++j) {

            if (donnees[i][j] == 1) {
                grille.getCellule(i, j).setEtat(std::make_unique<Vivant>());
            }
            else {
                grille.getCellule(i, j).setEtat(std::make_unique<Mort>());
            }
        }
    }
    std::cout << "Grille chargee avec succes." << std::endl;
    return true;
}

// Sauvegarde de la grille dans un fichier
bool GestionFichier::sauvegarderGrille(const Grille& grille, const std::string& chemin) {

    // Ouverture du fichier en écriture
    std::ofstream fichier(chemin);

    // Vérifie si le fichier est ouvert
    if (!fichier.is_open()) {
        std::cerr << "Erreur : impossible de sauvegarder " << chemin << std::endl;
        return false;
    }

    // Écriture des dimensions de la grille
    fichier << grille.getM() << " " << grille.getN() << "\n";

    // Écriture de la matrice ligne par ligne
    for (int i = 0; i < grille.getM(); ++i) {

        for (int j = 0; j < grille.getN(); ++j) {

            if (grille.getCellule(i, j).estVivante()) {
                fichier << 1;
            }
            else {
                fichier << 0;
            }

            // Séparateur entre les colonnes
            if (j < grille.getN() - 1) {
                fichier << " ";
            }
        }

        // Retour à la ligne après chaque rangée
        fichier << "\n";
    }

    // Fermeture du fichier
    fichier.close();

    // Vérification de l'écriture
    if (!fichier) {
        std::cerr << "Erreur pendant l'ecriture du fichier." << std::endl;
        return false;
    }

    return true;
}

// Création du dossier
bool GestionFichier::creerDossier(const std::filesystem::path& chemin) {

    // Utilisation d'une erreur
    std::error_code erreur;

    // Création du dossier
    std::filesystem::create_directories(chemin, erreur);

    // Affichage de l'erreur
    if (erreur) {
        std::cerr << "Erreur lors de la création du dossier : " << erreur.message() << std::endl;
        return false;
    }
    return true;
}

