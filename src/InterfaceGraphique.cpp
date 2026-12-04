#include "InterfaceGraphique.hpp"

#include <algorithm>
#include <iostream>
#include <memory>
#include <optional>
#include <SFML/Window/Keyboard.hpp>

#include "Jeu.hpp"
#include "Grille.hpp"
#include "Cellule.hpp"

namespace {
    constexpr unsigned int largeurPanneau = 260;
    constexpr int intervalleInitialMs = 100;
    constexpr int intervalleMinimumMs = 20;
    constexpr int intervalleMaximumMs = 1000;
}

InterfaceGraphique::InterfaceGraphique(Jeu& jeu, const std::string& cheminPolice, unsigned int tailleCellule) 
    : jeu(jeu),
      cheminPolice(cheminPolice),
      tailleCellule(std::max(1u, tailleCellule)) {
}

void InterfaceGraphique::dessinerTexte(sf::RenderWindow& fenetre, const sf::Font& police, const std::string& contenu, unsigned int taille, float x, float y, sf::Color couleur) const {
    sf::Text texte(police, contenu, taille);
    texte.setPosition({x, y});
    texte.setFillColor(couleur);
    fenetre.draw(texte);
}

void InterfaceGraphique::dessinerGrille(sf::RenderWindow& fenetre) const {
    const Grille& grille = jeu.getGrille(); 
    sf::RectangleShape cellule({ 
        static_cast<float>(tailleCellule - 1), 
        static_cast<float>(tailleCellule - 1) }
    );

    for (int i = 0; i < grille.getM(); ++i) {
        for (int j = 0; j < grille.getN(); ++j) {
            cellule.setPosition({
                static_cast<float>(j * static_cast<int>(tailleCellule)),
                static_cast<float>(i * static_cast<int>(tailleCellule))
            });

            cellule.setFillColor(
                grille.getCellule(i, j).estVivante()
                    ? sf::Color(100, 220, 140)
                    : sf::Color(40, 40, 48)
            );

            fenetre.draw(cellule);
        }
    }
}

void InterfaceGraphique::dessinerPanneau(sf::RenderWindow& fenetre, const sf::Font& police, float positionX, unsigned int hauteur, bool enPause, bool terminee, int intervalleMs) const {
    const sf::Color vert(100, 220, 140);

    sf::RectangleShape panneau({
        static_cast<float>(largeurPanneau),
        static_cast<float>(hauteur)
    });
    panneau.setPosition({positionX, 0.f});
    panneau.setFillColor(sf::Color(32, 35, 42));
    fenetre.draw(panneau);

    dessinerTexte(fenetre, police, "COMMANDES", 25,
                  positionX + 20.f, 25.f, vert);

    sf::RectangleShape separateur({220.f, 2.f});
    separateur.setPosition({positionX + 20.f, 65.f});
    separateur.setFillColor(vert);
    fenetre.draw(separateur);

    dessinerTexte(fenetre, police, "ESPACE", 16, positionX + 20.f, 95.f, vert);
    dessinerTexte(fenetre, police, "Pause / Reprendre", 14, positionX + 20.f, 120.f);

    dessinerTexte(fenetre, police, "FLECHE DROITE", 16, positionX + 20.f, 165.f, vert);
    dessinerTexte(fenetre, police, "Generation suivante", 14, positionX + 20.f, 190.f);

    dessinerTexte(fenetre, police, "FLECHE HAUT", 16, positionX + 20.f, 235.f, vert);
    dessinerTexte(fenetre, police, "Accelerer", 14, positionX + 20.f, 260.f);

    dessinerTexte(fenetre, police, "FLECHE BAS", 16, positionX + 20.f, 305.f, vert);
    dessinerTexte(fenetre, police, "Ralentir", 14, positionX + 20.f, 330.f);

    dessinerTexte(fenetre, police, "R", 16, positionX + 20.f, 375.f, vert);
    dessinerTexte(fenetre, police, "Reinitialiser", 14, positionX + 20.f, 400.f);

    dessinerTexte(fenetre, police, "ECHAP", 16, positionX + 20.f, 445.f, vert);
    dessinerTexte(fenetre, police, "Quitter", 14, positionX + 20.f, 470.f);

    dessinerTexte(fenetre, police, "ETAT", 18, positionX + 20.f, 520.f, vert);

    const std::string texteEtat =
        terminee ? "Terminee" : (enPause ? "En pause" : "En cours");

    dessinerTexte(fenetre, police, texteEtat, 15, positionX + 20.f, 550.f);
    dessinerTexte(
        fenetre,
        police,
        "Intervalle : " + std::to_string(intervalleMs) + " ms",
        14,
        positionX + 20.f,
        590.f
    );
}

void InterfaceGraphique::lancer() {
    const Grille& grille = jeu.getGrille();

    const unsigned int largeurGrille =
        static_cast<unsigned int>(grille.getN()) * tailleCellule;
    const unsigned int hauteurGrille =
        static_cast<unsigned int>(grille.getM()) * tailleCellule;

    const unsigned int largeurFenetre = largeurGrille + largeurPanneau;
    const unsigned int hauteurFenetre = std::max(hauteurGrille, 620u);

    sf::RenderWindow fenetre(
        sf::VideoMode({largeurFenetre, hauteurFenetre}),
        "Jeu de la Vie - Conway"
    );

    fenetre.setFramerateLimit(60);

    sf::Font police;
    if (!police.openFromFile(cheminPolice)) {
        std::cerr << "Erreur : impossible de charger la police : "
                  << cheminPolice << '\n';
        return;
    }

    bool enPause = false;
    bool terminee = jeu.estTermine();
    int intervalleMs = intervalleInitialMs;
    sf::Clock horloge;

    while (fenetre.isOpen()) {
        while (const std::optional<sf::Event> evenement = fenetre.pollEvent()) {
            if (evenement->is<sf::Event::Closed>()) {
                fenetre.close();
            }

            if (const auto* touche = evenement->getIf<sf::Event::KeyPressed>()) {
                switch (touche->code) {
                    case sf::Keyboard::Key::Space:
                        if (!terminee) {
                            enPause = !enPause;
                            horloge.restart();
                        }
                        break;

                    case sf::Keyboard::Key::Right:
                        if (enPause && !terminee) {
                            jeu.executerTour();
                            terminee = jeu.estTermine();
                        }
                        break;

                    case sf::Keyboard::Key::Up:
                        intervalleMs = std::max(
                            intervalleMinimumMs,
                            intervalleMs - 20
                        );
                        break;

                    case sf::Keyboard::Key::Down:
                        intervalleMs = std::min(
                            intervalleMaximumMs,
                            intervalleMs + 20
                        );
                        break;

                    case sf::Keyboard::Key::Escape:
                        fenetre.close();
                        break;

                    default:
                        break;
                }
            }
        }

        if (!enPause && !terminee &&
            horloge.getElapsedTime().asMilliseconds() >= intervalleMs) {
            jeu.executerTour();
            terminee = jeu.estTermine();

            if (terminee) {
                enPause = true;
                std::cout << "Simulation terminee.\n";
            }

            horloge.restart();
        }

        fenetre.clear(sf::Color(25, 25, 30));
        dessinerGrille(fenetre);
        dessinerPanneau(
            fenetre,
            police,
            static_cast<float>(largeurGrille),
            hauteurFenetre,
            enPause,
            terminee,
            intervalleMs
        );
        fenetre.display();
    }
}
