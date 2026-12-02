#include <SFML/Graphics.hpp> //Inclusion pour l'interface graphique
#include <memory> //Inclusion pour make_unique
#include <iostream> //Inclusion pour afficher des messages
#include <optional> //Inclusion pour l'interface graphique
#include <fstream> //Inclusion pour récupérer les dimensions du fichier

//Inclusion des fichiers
#include "Jeu.hpp"
#include "RegleConway.hpp"
#include "Grille.hpp"
#include "Cellule.hpp"

const int cellSize = 10; //Taille d'une cellule en pixel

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
void lancerModeGraphique(const std::string& nomFichier, int t_max, int lignes, int colonnes) {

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

        if (!enPause && !jeu.estTermine()) {
            jeu.executerTour();
        }

        renderGrid(window, jeu);

        sf::sleep(sf::milliseconds(100));
    }
}

void lancerModeConsole(const std::string& nomFichier, int t_max, int lignes, int colonnes) {

    auto regle = std::make_unique<RegleConway>();
    Jeu jeu(lignes, colonnes, std::move(regle), t_max);

    jeu.chargerGrille(nomFichier);
    jeu.executerModeConsole("resultats");
}

// Programme principal
int main() {

    std::cout << "======================================" << std::endl;
    std::cout << "          JEU DE LA VIE" << std::endl;
    std::cout << "======================================" << std::endl;

    std::cout << "\nBienvenue dans le Jeu de la Vie !" << std::endl;

    std::string nomFichier;
    std::cout << "\nNom du fichier de configuration : ";
    std::cin >> nomFichier;

    int lignes;
    int colonnes;

    if (!lireDimensions(nomFichier, lignes, colonnes)) {
        return 1;
    }

    std::cout << "\nDimensions de la grille : "
          << lignes << " x " << colonnes << std::endl;

    int t_max;

    std::cout << "\nNombre maximal d'iterations : ";
    std::cin >> t_max;

    if (t_max <= 0) {
        std::cout << "Erreur : le nombre d'iterations doit etre positif." << std::endl;
        return 1;
    }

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
                lancerModeConsole(nomFichier, t_max, lignes, colonnes);
                break;

            case 2:
                std::cout << "\nLancement du mode Graphique..." << std::endl;
                lancerModeGraphique(nomFichier,t_max, lignes, colonnes);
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
