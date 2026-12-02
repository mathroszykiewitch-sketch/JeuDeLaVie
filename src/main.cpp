#include <SFML/Graphics.hpp> //Inclusion pour l'interface graphique
#include <memory> //Inclusion pour make_unique
#include <iostream> //Inclusion pour afficher des messages
#include <optional> //Inclusion pour l'interface graphique

//Inclusion des fichiers
#include "Jeu.hpp"
#include "RegleConway.hpp"
#include "Grille.hpp"
#include "Cellule.hpp"

const int cellSize = 10; //Taille d'une cellule en pixel
const int gridWidth = 80;   // Nombre de colonne dans la grille
const int gridHeight = 80;   // Nombre de ligne dans la grille

//Fonction dessinant dans la grille
void renderGrid(sf::RenderWindow &window, const Jeu &jeu) {

    //Efface l'affichage précédent
    window.clear(sf::Color::Black);
    
    //Crée un rectangle (cellule) avec un espace entre les cellules
    sf::RectangleShape cell(sf::Vector2f(static_cast<float>(cellSize - 1), static_cast<float>(cellSize - 1)));
    cell.setFillColor(sf::Color::White); // Définit les cellules blanhces

    const Grille &grille = jeu.getGrille(); //Récupère la grille de jeu

    //Parcrout toutes les lignes
    for (int i = 0; i < grille.getM(); ++i) {
        //Parcorut toutes les colonnes
        for (int j = 0; j < grille.getN(); ++j) {

            //Vérifie si la cellule est vivante
            if (grille.getCellule(i, j).estVivante()) {
                cell.setPosition({static_cast<float>(j * cellSize), static_cast<float>(i * cellSize)}); //Positionne la cellule
                window.draw(cell);//Dessine la cellule
            }
        }
    }
    window.display(); //Affichage dans la fenêtre
}

// Lancement du mode graphique
void lancerModeGraphique() {

    auto regle = std::make_unique<RegleConway>();
    Jeu jeu(gridHeight, gridWidth, std::move(regle), 10000);

    sf::RenderWindow window(
        sf::VideoMode({
            static_cast<unsigned int>(gridWidth * cellSize),
            static_cast<unsigned int>(gridHeight * cellSize)
        }),
        "Jeu de la Vie - Mode Graphique (SFML)"
    );

    bool enPause = true;

    while (window.isOpen()) {

        while (const std::optional<sf::Event> event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {

                if (keyPressed->code == sf::Keyboard::Key::Space) {
                    enPause = !enPause;

                    std::cout << (enPause
                        ? "Simulation en Pause"
                        : "Simulation en Cours...") << std::endl;
                }

                if (keyPressed->code == sf::Keyboard::Key::R) {
                    enPause = true;
                    std::cout << "Simulation mise en pause." << std::endl;
                }
            }
        }

        if (!enPause) {
            jeu.executerTour();
        }

        renderGrid(window, jeu);

        sf::sleep(sf::milliseconds(100));
    }
}

// Lancement du mode console
void lancerModeConsole() {

    auto regle = std::make_unique<RegleConway>();
    Jeu jeu(gridHeight, gridWidth, std::move(regle), 10000);

    jeu.executerModeConsole();
}

// Programme principal
int main() {

    std::cout << "======================================" << std::endl;
    std::cout << "          JEU DE LA VIE" << std::endl;
    std::cout << "======================================" << std::endl;

    std::cout << "\nBienvenue dans le Jeu de la Vie !" << std::endl;
    std::cout << "Lancement du programme..." << std::endl;

    int choix;

    do {
        std::cout << "\n========== CHOIX DU MODE ==========" << std::endl;
        std::cout << "1. Mode Console" << std::endl;
        std::cout << "2. Mode Graphique" << std::endl;
        std::cout << "0. Quitter le jeu" << std::endl;
        std::cout << "==================================" << std::endl;

        std::cout << "Votre choix : ";
        std::cin >> choix;

        switch (choix) {

            case 1:
                std::cout << "\nLancement du mode Console..." << std::endl;
                lancerModeConsole();
                break;

            case 2:
                std::cout << "\nLancement du mode Graphique..." << std::endl;
                lancerModeGraphique();
                break;

            case 0:
                std::cout << "\nFermeture du Jeu de la Vie. Au revoir !" << std::endl;
                break;

            default:
                std::cout << "\nChoix invalide. Veuillez recommencer." << std::endl;
                break;
        }

    } while (choix != 0);

    return 0;
}



int main() {
    auto regle = std::make_unique<RegleConway>(); //Création de la règle 
    Jeu jeu(gridHeight, gridWidth, std::move(regle), 50); //Création du jeu

    sf::RenderWindow window(
        sf::VideoMode({static_cast<unsigned int>(gridWidth * cellSize), 
                       static_cast<unsigned int>(gridHeight * cellSize)}), 
        "Jeu de la Vie - Mode Graphique (SFML)"
    ); //Création de la fenêtre graphique

    bool enPause = true; //Simulation commence en pause

    while (window.isOpen()) {
        // Syntaxe SFML 3.0 pour la gestion des événements
        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::Space) {
                    enPause = !enPause;
                    std::cout << (enPause ? "Simulation en Pause" : "Simulation en Cours...") << std::endl;
                }
                if (keyPressed->code == sf::Keyboard::Key::R) {
                    enPause = true;
                    std::cout << "Simulation Réinitialisée (Stop)" << std::endl;
                }
            }
        }

        if (!enPause) {
            jeu.executerTour();
        }

        renderGrid(window, jeu);

        sf::sleep(sf::milliseconds(100));
    }

    return 0;
}
