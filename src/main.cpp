// Inclusions
#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <filesystem>
#include <memory>

#include "Jeu.hpp"
#include "RegleConway.hpp"
#include "Fichier.hpp"
#include "InterfaceGraphique.hpp"
#include "InterfaceConsole.hpp"

// Methode lisant les dimensions de la matrice
bool lireDimensions(const std::string& nomFichier,int& l,int& c) {

    std::ifstream fichier(nomFichier);

    // Vérifie si le fichier et ouvert
    if (!fichier.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir le fichier."<< std::endl;
        return false;
    }

    // Lecture et vérification des dimensions
    if (!(fichier >> l >> c) || l <= 0 || c <= 0) {
        std::cerr << "Erreur : dimensions invalides." << std::endl;
        return false;
    }
    return true;
}

// Création d'un objet jeu
std::unique_ptr<Jeu> creerJeu(const std::string& nomFichier, int l, int c, int t_max) {

    // Création du jeu avec les dimensions et la règle de Conway
    auto jeu = std::make_unique<Jeu>( l, c, std::make_unique<RegleConway>(), t_max);

    // Vérification du chargement de la grille
    if (!GestionFichier::chargerGrille(jeu->getGrille(), nomFichier)) {
        return nullptr;
    }
    return jeu;
}

// Lance la simulation de l'interface graphique
void lancerModeGraphique(const std::string& nomFichier, int t_max, int l, int c) {

    // Crée le jeu et charge sa grille
    auto jeu = creerJeu(nomFichier, l, c, t_max);

    // Interruption du chargement si problème
    if (!jeu) {
        return;
    }

    // Crée et lance l'interface du jeu
    InterfaceGraphique interface(*jeu);
    interface.lancer();
}

//  Lance la simulation de l'interface console
void lancerModeConsole(const std::string& nomFichier, int t_max, int l, int c) {

    // Crée le jeu et charge sa grille
    auto jeu = creerJeu(nomFichier, l, c, t_max);

    // Interruption du chargement si problème
    if (!jeu) {
        return;
    }

    // Fichier et Dossier
    std::filesystem::path cheminEntree(nomFichier); // Récupération du fichier d'entrée
    std::string nomSortie = cheminEntree.stem().string() + "_out"; // Nom du dossier
    std::filesystem::path dossierSortie = cheminEntree.parent_path() / nomSortie; // Dossier de sortie crée à côté du fichier d'entrée

    // Crée et lance l'interface du jeu
    InterfaceConsole interface(*jeu, dossierSortie.string());
    interface.lancer();
}

int main(int argc, char* argv[]) {

    // Vérification du nombre d'arguments
    if (argc > 2) {std::cerr << "Utilisation : " << argv[0] << " [nom_fichier]" << std::endl;
        return 1;
    }

    std::cout << "____________________________________" << std::endl;
    std::cout << "          JEU DE LA VIE             " << std::endl;
    std::cout << "____________________________________" << std::endl;

    // Variables pour l'éxécution
    std::string nomFichier;
    int l = 0;
    int c = 0;
    int t_max = 0;
    int choix = -1;

    char changerFichier = 'o';

    // Indique si un fichier a été fourni en argument
    bool utiliserArgument = (argc == 2);

    do {
        // Choix du fichier
        if (utiliserArgument) {

            // Utilisation du fichier transmis en argument
            nomFichier = argv[1];
            utiliserArgument = false;

            std::cout << "\nFichier fourni : " << nomFichier << std::endl;

        } else {
            // Demande du chemin du fichier
            std::cout << "\nEntrez le nom du fichier : ";
            std::getline(std::cin >> std::ws, nomFichier);
        }

        // Vérification du fichier et récupération des dimensions
        if (!lireDimensions(nomFichier, l, c)) {

            std::cerr << "Impossible de charger ce fichier." << std::endl;

            // Si le fichier venait de la ligne de commande
            if (argc == 2 && nomFichier == argv[1]) {
                return 1;
            }
            continue;
        }
        std::cout << "\nDimensions de la grille : " << l << " x " << c << std::endl;

        // Demande du nombre maximal d'itérations
        do {

            std::cout << "\nNombre maximal d'iterations : ";

            if (!(std::cin >> t_max)) {

                std::cout << "Veuillez entrer un nombre entier." << std::endl;

                // Réinitialisation de l'erreur
                std::cin.clear();

                // Suppression des caractères invalides
                std::cin.ignore( std::numeric_limits<std::streamsize>::max(), '\n');
                t_max = 0;
            }
            else if (t_max <= 0) {
                // Refus de valeurs nulles ou négatives
                std::cout << "Le nombre d'iterations doit etre positif." << std::endl;
            }
        } while (t_max <= 0);

        // Choix du mode de fonctionnement
        do {
            std::cout << "\n_________ MENU _________" << std::endl;
            std::cout << "1 - Mode console" << std::endl;
            std::cout << "2 - Mode graphique" << std::endl;
            std::cout << "0 - Quitter" << std::endl;
            std::cout << "Votre choix : ";

            // Vérification de la validité
            if (!(std::cin >> choix)) {

                std::cout << "Veuillez entrer un nombre valide." << std::endl;
                std::cin.clear();
                std::cin.ignore( std::numeric_limits<std::streamsize>::max(), '\n');

                choix = -1;
            }
            else if (choix < 0 || choix > 2) {

                std::cout << "Choix invalide." << std::endl;
            }

        } while (choix < 0 || choix > 2);

        // Exécution du mode choisi
        switch (choix) {

            case 1:
                lancerModeConsole(nomFichier, t_max, l, c);
                break;

            case 2:
                lancerModeGraphique(nomFichier, t_max, l, c);
                break;

            case 0:
                std::cout << "\nFermeture du programme." << std::endl;
                break;
        }

        // Choix de charger un nouveau fichier
        if (choix != 0) {

            do {

                std::cout << "\nVoulez-vous charger un autre fichier ? (o/n) : ";
                std::cin >> changerFichier;

                // Vérification de la réponse saisie
                if (changerFichier != 'o' && changerFichier != 'O' && changerFichier != 'n' && changerFichier != 'N') {

                    std::cout << "Veuillez repondre par o ou n." << std::endl;
                }

            } while (changerFichier != 'o' && changerFichier != 'O' && changerFichier != 'n' && changerFichier != 'N');
        }

    } while ((changerFichier == 'o' || changerFichier == 'O') && choix != 0);

    std::cout << "\nMerci d'avoir joue au Jeu de la Vie !" << std::endl;

    return 0;
}