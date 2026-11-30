#include <SFML/Graphics.hpp>
#include <memory>
#include <iostream>
#include <optional>
#include "Jeu.hpp"
#include "RegleConway.hpp"
#include "Grille.hpp"
#include "Cellule.hpp"

const int cellSize = 10;
const int gridWidth = 80;   
const int gridHeight = 80;  

void renderGrid(sf::RenderWindow &window, const Jeu &jeu) {
    window.clear(sf::Color::Black);
    
    sf::RectangleShape cell(sf::Vector2f(static_cast<float>(cellSize - 1), static_cast<float>(cellSize - 1)));
    cell.setFillColor(sf::Color::White);

    const Grille &grille = jeu.getGrille();
    for (int i = 0; i < grille.getM(); ++i) {
        for (int j = 0; j < grille.getN(); ++j) {
            if (grille.getCellule(i, j).estVivante()) {
                cell.setPosition({static_cast<float>(j * cellSize), static_cast<float>(i * cellSize)});
                window.draw(cell);
            }
        }
    }
    window.display();
}

int main() {
    auto regle = std::make_unique<RegleConway>();
    Jeu jeu(gridHeight, gridWidth, std::move(regle), 10000);

    sf::RenderWindow window(
        sf::VideoMode({static_cast<unsigned int>(gridWidth * cellSize), 
                       static_cast<unsigned int>(gridHeight * cellSize)}), 
        "Jeu de la Vie - Mode Graphique (SFML)"
    );

    bool enPause = true;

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