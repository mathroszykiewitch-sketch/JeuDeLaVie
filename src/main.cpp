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


// =====================================================
// LECTURE DES DIMENSIONS
// =====================================================

bool lireDimensions(
    const std::string& nomFichier,
    int& lignes,
    int& colonnes
) {

    std::ifstream fichier(nomFichier);

    if (!fichier.is_open()) {

        std::cerr << "Erreur : impossible d'ouvrir le fichier."
                  << std::endl;

        return false;
    }

    if (!(fichier >> lignes >> colonnes) ||
        lignes <= 0 ||
        colonnes <= 0) {

        std::cerr << "Erreur : dimensions invalides."
                  << std::endl;

        return false;
    }

    return true;
}


// =====================================================
// CREATION DU JEU
// =====================================================

std::unique_ptr<Jeu> creerJeu(
    const std::string& nomFichier,
    int lignes,
    int colonnes,
    int t_max
) {

    auto jeu = std::make_unique<Jeu>(
        lignes,
        colonnes,
        std::make_unique<RegleConway>(),
        t_max
    );

    // Chargement délégué à GestionFichier.
    if (!GestionFichier::chargerGrille(
        jeu->getGrille(),
        nomFichier
    )) {
        return nullptr;
    }

    return jeu;
}


// =====================================================
// MODE GRAPHIQUE
// =====================================================

void lancerModeGraphique(
    const std::string& nomFichier,
    int t_max,
    int lignes,
    int colonnes
) {

    auto jeu = creerJeu(
        nomFichier,
        lignes,
        colonnes,
        t_max
    );

    if (!jeu) {
        return;
    }

    InterfaceGraphique interface(*jeu);

    interface.lancer();
}


// =====================================================
// MODE CONSOLE
// =====================================================

void lancerModeConsole(
    const std::string& nomFichier,
    int t_max,
    int lignes,
    int colonnes
) {

    auto jeu = creerJeu(
        nomFichier,
        lignes,
        colonnes,
        t_max
    );

    if (!jeu) {
        return;
    }

    std::filesystem::path cheminEntree(nomFichier);

    std::string nomSortie =
        cheminEntree.stem().string() + "_out";

    std::filesystem::path dossierSortie =
        cheminEntree.parent_path() / nomSortie;

    InterfaceConsole interface(
        *jeu,
        dossierSortie.string()
    );

    interface.lancer();
}


// =====================================================
// PROGRAMME PRINCIPAL
// =====================================================

int main(int argc, char* argv[]) {
    if (argc > 2) {
    std::cerr << "Usage : " << argv[0]
              << " [fichier_grille]" << std::endl;
    return 1;
}

    std::cout
        << "======================================"
        << std::endl;

    std::cout
        << "             JEU DE LA VIE"
        << std::endl;

    std::cout
        << "======================================"
        << std::endl;


    std::string nomFichier;

    int lignes = 0;
    int colonnes = 0;
    int t_max = 0;
    int choix = -1;

    char changerFichier = 'o';

bool utiliserArgument = (argc == 2);
    do {

        // ---------------------------------------------
        // FICHIER DE CONFIGURATION
        // ---------------------------------------------

        if (argc == 2) {
    nomFichier = argv[1];
    std::cout << "\nFichier de configuration : "
              << nomFichier << std::endl;
}
else {
    std::cout
        << "\nNom du fichier de configuration : ";

    std::getline(
        std::cin >> std::ws,
        nomFichier
    );
}
        if (!lireDimensions(
            nomFichier,
            lignes,
            colonnes
        )) {
            continue;
        }

        std::cout
            << "\nDimensions de la grille : "
            << lignes << " x " << colonnes
            << std::endl;


        // ---------------------------------------------
        // NOMBRE MAXIMAL D'ITERATIONS
        // ---------------------------------------------

        do {

            std::cout
                << "\nNombre maximal d'iterations : ";

            if (!(std::cin >> t_max)) {

                std::cout
                    << "Erreur : veuillez saisir un entier."
                    << std::endl;

                std::cin.clear();

                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(),
                    '\n'
                );

                t_max = 0;
            }

            if (t_max <= 0) {

                std::cout
                    << "Le nombre d'iterations doit etre positif."
                    << std::endl;
            }

        } while (t_max <= 0);


        // ---------------------------------------------
        // CHOIX DU MODE
        // ---------------------------------------------

        do {

            std::cout
                << "\n========== CHOIX DU MODE =========="
                << std::endl;

            std::cout << "1. Mode Console" << std::endl;
            std::cout << "2. Mode Graphique" << std::endl;
            std::cout << "0. Quitter le jeu" << std::endl;

            std::cout
                << "==================================="
                << std::endl;

            std::cout << "Votre choix : ";


            if (!(std::cin >> choix)) {

                std::cout
                    << "Erreur : veuillez saisir un nombre."
                    << std::endl;

                std::cin.clear();

                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(),
                    '\n'
                );

                choix = -1;

                continue;
            }


            switch (choix) {

                case 1:

                    lancerModeConsole(
                        nomFichier,
                        t_max,
                        lignes,
                        colonnes
                    );

                    break;


                case 2:

                    lancerModeGraphique(
                        nomFichier,
                        t_max,
                        lignes,
                        colonnes
                    );

                    break;


                case 0:

                    std::cout
                        << "\nFermeture du Jeu de la Vie."
                        << std::endl;

                    return 0;


                default:

                    std::cout
                        << "\nChoix invalide."
                        << std::endl;

                    break;
            }

        } while (
            choix != 1 &&
            choix != 2 &&
            choix != 0
        );


        if (choix == 0) {
            break;
        }


        // ---------------------------------------------
        // CHANGEMENT DE FICHIER
        // ---------------------------------------------

        std::cout
            << "\nSouhaitez-vous changer de fichier ? (o/n) : ";

        std::cin >> changerFichier;


        while (
            changerFichier != 'o' &&
            changerFichier != 'O' &&
            changerFichier != 'n' &&
            changerFichier != 'N'
        ) {

            std::cout
                << "Reponse invalide. Saisissez o ou n : ";

            std::cin >> changerFichier;
        }

    } while (
        changerFichier == 'o' ||
        changerFichier == 'O'
    );


    std::cout
        << "\nFermeture du Jeu de la Vie. Au revoir !"
        << std::endl;

    return 0;
}