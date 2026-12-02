#include <SFML/Graphics.hpp>
#include <memory>
#include <iostream>
#include <optional>
#include <fstream>
#include <filesystem>
#include <limits>
#include <string>

// Inclusion des fichiers
#include "Jeu.hpp"
#include "RegleConway.hpp"
#include "Grille.hpp"
#include "Cellule.hpp"

const int cellSize = 10;


// Lecture des dimensions du fichier
bool lireDimensions(const std::string& nomFichier, int& lignes, int& colonnes) {

    std::ifstream fichier(nomFichier);

    if (!fichier.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir le fichier." << std::endl;
        return false;
    }

    fichier >> lignes >> colonnes;

    if (!fichier || lignes <= 0 || colonnes <= 0) {
        std::cerr << "Erreur : dimensions invalides." << std::endl;
        return false;
    }

    return true;
}


// Dessin de la grille
void renderGrid(sf::RenderWindow& window, const Jeu& jeu) {

    window.clear(sf::Color::Black);

    sf::RectangleShape cell(
        sf::Vector2f(
            static_cast<float>(cellSize - 1),
            static_cast<float>(cellSize - 1)
        )
    );

    cell.setFillColor(sf::Color::White);

    const Grille& grille = jeu.getGrille();

    for (int i = 0; i < grille.getM(); ++i) {

        for (int j = 0; j < grille.getN(); ++j) {

            if (grille.getCellule(i, j).estVivante()) {

                cell.setPosition({
                    static_cast<float>(j * cellSize),
                    static_cast<float>(i * cellSize)
                });

                window.draw(cell);
            }
        }
    }

    window.display();
}


// Lancement du mode graphique
void lancerModeGraphique(const std::string& nomFichier,int t_max,int lignes,int colonnes) {

    auto regle = std::make_unique<RegleConway>();

    Jeu jeu(lignes, colonnes, std::move(regle), t_max);

    jeu.chargerGrille(nomFichier);

    sf::RenderWindow window(
        sf::VideoMode({
            static_cast<unsigned int>(colonnes * cellSize),
            static_cast<unsigned int>(lignes * cellSize)
        }),
        "Jeu de la Vie - Mode Graphique (SFML)"
    );

    bool enPause = true;

    while (window.isOpen()) {

        while (const std::optional<sf::Event> event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* keyPressed =
                event->getIf<sf::Event::KeyPressed>()) {

                if (keyPressed->code == sf::Keyboard::Key::Space) {

                    enPause = !enPause;

                    std::cout << (enPause
                        ? "Simulation en pause."
                        : "Simulation en cours...")
                        << std::endl;
                }

                if (keyPressed->code == sf::Keyboard::Key::R) {

                    enPause = true;

                    std::cout << "Simulation mise en pause."
                              << std::endl;
                }
            }
        }

        if (!enPause && !jeu.estTermine()) {
            jeu.executerTour();
        }

        renderGrid(window, jeu);

        sf::sleep(sf::milliseconds(100));
    }
}


// Lancement du mode console
void lancerModeConsole(const std::string& nomFichier,int t_max,int lignes,int colonnes) {

    auto regle = std::make_unique<RegleConway>();

    Jeu jeu(lignes, colonnes, std::move(regle), t_max);

    // Chargement de la grille initiale
    jeu.chargerGrille(nomFichier);

    // Récupération du nom du fichier sans extension
    std::filesystem::path cheminEntree(nomFichier);

    std::string nomSortie =
        cheminEntree.stem().string() + "_out";

    // Création du chemin du dossier de sortie
    std::filesystem::path dossierSortie =
        cheminEntree.parent_path() / nomSortie;

    // Exécution et sauvegarde des itérations
    jeu.executerModeConsole(dossierSortie.string());
}


// Programme principal
int main() {

    std::cout << "======================================" << std::endl;
    std::cout << "             JEU DE LA VIE" << std::endl;
    std::cout << "======================================" << std::endl;

    std::cout << "\nBienvenue dans le Jeu de la Vie !" << std::endl;

    std::string nomFichier;

    int lignes;
    int colonnes;
    int t_max;
    int choix;
    char changerFichier;

    // Boucle principale : permet de changer de fichier
    do {

        // Demande du fichier
        std::cout << "\nNom du fichier de configuration : ";

        std::getline(std::cin >> std::ws, nomFichier);

        // Lecture des dimensions
        if (!lireDimensions(nomFichier, lignes, colonnes)) {
            std::cout << "Impossible de charger ce fichier." << std::endl;
            continue;
        }

        std::cout << "\nDimensions de la grille : "
                  << lignes << " x " << colonnes << std::endl;


        // Demande du nombre d'itérations
        do {

            std::cout << "\nNombre maximal d'iterations : ";

            if (!(std::cin >> t_max)) {

                std::cout << "Erreur : veuillez saisir un nombre entier."<< std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
                t_max = 0;
            }

            if (t_max <= 0) {
                std::cout << "Erreur : le nombre d'iterations doit etre positif."
                          << std::endl;
            }

        } while (t_max <= 0);


        // Choix du mode
        do {

            std::cout << "\n========== CHOIX DU MODE =========="
                      << std::endl;

            std::cout << "1. Mode Console" << std::endl;
            std::cout << "2. Mode Graphique" << std::endl;
            std::cout << "0. Quitter le jeu" << std::endl;

            std::cout << "===================================" << std::endl;

            std::cout << "Votre choix : ";

            if (!(std::cin >> choix)) {

                std::cout << "Erreur : veuillez saisir un nombre."<< std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');

                choix = -1;
                continue;
            }

            switch (choix) {

                case 1:

                    std::cout << "\nLancement du mode Console..."<< std::endl;
                    lancerModeConsole(nomFichier, t_max, lignes, colonnes);
                    break;


                case 2:

                    std::cout << "\nLancement du mode Graphique..."<< std::endl;
                    lancerModeGraphique(nomFichier, t_max, lignes, colonnes);
                    break;


                case 0:

                    std::cout << "\nFermeture du Jeu de la Vie. Au revoir !"<< std::endl;
                    return 0;


                default:

                    std::cout << "\nChoix invalide. Veuillez recommencer." << std::endl;
                    break;
            }

        } while (choix != 1 && choix != 2);


        //  Demande si l'utilisateur souhaite changer de fichier
        std::cout << "\nSouhaitez-vous changer de fichier ? (o/n) : ";

        std::cin >> changerFichier;

        while (changerFichier != 'o' &&
               changerFichier != 'O' &&
               changerFichier != 'n' &&
               changerFichier != 'N') {

            std::cout << "Reponse invalide. Saisissez o ou n : ";
            std::cin >> changerFichier;
        }

    } while (changerFichier == 'o' || changerFichier == 'O');


    std::cout << "\nFermeture du Jeu de la Vie. Au revoir !"
              << std::endl;

    return 0;
}