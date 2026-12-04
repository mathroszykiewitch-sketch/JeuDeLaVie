// Inclusions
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
    constexpr unsigned int largeurPanneau = 260; // largeur du panneau
    constexpr int intervalleInitialMs = 100; // Delai de base
    constexpr int intervalleMinimumMs = 10; // Delai min
    constexpr int intervalleMaximumMs = 2000; // Delai max

    // Couleurs
    const sf::Color vert(100, 220, 140);
    const sf::Color grisF(40, 40, 48);
    const sf::Color grisC(32, 35, 42);
}

// Constructeur
InterfaceGraphique::InterfaceGraphique(Jeu& jeu, const std::string& cheminPolice, unsigned int tailleCellule) 
    : jeu(jeu),
      cheminPolice(cheminPolice),
      tailleCellule(std::max(1u, tailleCellule)) {
}

// Méthode gérant l'écriture du texte
void InterfaceGraphique::Texte(sf::RenderWindow& fenetre, const sf::Font& police, const std::string& contenu, unsigned int taille, float x, float y, sf::Color couleur) const {
    sf::Text texte(police, contenu, taille);
    texte.setPosition({x, y});
    texte.setFillColor(couleur);
    fenetre.draw(texte);
}

// Méthode qui génère la Grille du jeu
void InterfaceGraphique::GGrille(sf::RenderWindow& fenetre) const {
    const Grille& grille = jeu.getGrille(); 
    
    // On crée une cellule sous forme de rectangle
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

            if (grille.getCellule(i, j).estVivante()) {
                cellule.setFillColor(vert);
            }
            else {
                cellule.setFillColor(grisF);
            }
            fenetre.draw(cellule);
        }
    }
}

// Methode générant le panneau de l'interface graphique
void InterfaceGraphique::Panneau(sf::RenderWindow& fenetre, const sf::Font& police, float positionX, unsigned int hauteur, bool enPause, bool terminee, int intervalleMs) const {

    sf::RectangleShape panneau({
        static_cast<float>(largeurPanneau),
        static_cast<float>(hauteur)
    });
    panneau.setPosition({positionX, 0.f});
    panneau.setFillColor(grisC);
    fenetre.draw(panneau);

    Texte(fenetre, police, "COMMANDES", 20, positionX + 20.f, 35.f, vert);

    sf::RectangleShape separateur({220.f, 2.f});
    separateur.setPosition({positionX + 20.f, 65.f});
    separateur.setFillColor(vert);
    fenetre.draw(separateur);

    Texte(fenetre, police, "ESPACE", 16, positionX + 20.f, 90.f, vert);
    Texte(fenetre, police, "Pause / Reprendre", 14, positionX + 20.f, 115.f);

    Texte(fenetre, police, "FLECHE DROITE", 16, positionX + 20.f, 165.f, vert);
    Texte(fenetre, police, "Generation suivante", 14, positionX + 20.f, 190.f);

    Texte(fenetre, police, "FLECHE HAUT", 16, positionX + 20.f, 240.f, vert);
    Texte(fenetre, police, "Accelerer", 14, positionX + 20.f, 265.f);

    Texte(fenetre, police, "FLECHE BAS", 16, positionX + 20.f, 315.f, vert);
    Texte(fenetre, police, "Ralentir", 14, positionX + 20.f, 340.f);

    Texte(fenetre, police, "ECHAP", 16, positionX + 20.f, 390.f, vert);
    Texte(fenetre, police, "Quitter", 14, positionX + 20.f, 415.f);

    Texte(fenetre, police, "ETAT DE LA SIMULATION", 17, positionX + 20.f, 475.f, vert);

    std::string texteEtat;

    if (terminee) {
        texteEtat = "Terminee";
    }
    else if (enPause) {
        texteEtat = "En pause";
    }
    else {
        texteEtat = "En cours";
    }

    Texte(fenetre, police, texteEtat, 15, positionX + 20.f, 510.f);
    Texte(fenetre, police, "Intervalle : " + std::to_string(intervalleMs) + " ms", 14, positionX + 20.f, 550.f);
}

// Methode lançant l'interface graphique
void InterfaceGraphique::lancer() {
    const Grille& grille = jeu.getGrille();

    //Dimensionnement de la fenêtre
    const unsigned int largeurGrille = static_cast<unsigned int>(grille.getN()) * tailleCellule;
    const unsigned int hauteurGrille =static_cast<unsigned int>(grille.getM()) * tailleCellule;

    const unsigned int largeurFenetre = largeurGrille + largeurPanneau;
    const unsigned int hauteurFenetre = std::max(hauteurGrille, 620u);

    sf::RenderWindow fenetre(sf::VideoMode({largeurFenetre, hauteurFenetre}),"Jeu de la Vie");

    fenetre.setFramerateLimit(60);

    // Police choisie
    sf::Font police;
    if (!police.openFromFile(cheminPolice)) {
        std::cerr << "Erreur : impossible de charger la police : " << cheminPolice << '\n';
        return;
    }

    // Gestion des boutons et fermeture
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
                    case sf::Keyboard::Key::Space: // Gestion de la pause
                        if (!terminee) {
                            enPause = !enPause;
                            horloge.restart();
                        }
                        break;

                    case sf::Keyboard::Key::Right:
                        if (enPause && !terminee) { // Gestion du suivant
                            jeu.executerTour();
                            terminee = jeu.estTermine();
                        }
                        break;

                    case sf::Keyboard::Key::Up: // Gestion de l'accélération
                        intervalleMs = std::max(
                            intervalleMinimumMs,
                            intervalleMs - 10
                        );
                        break;

                    case sf::Keyboard::Key::Down: // Gestion du ralentis
                        intervalleMs = std::min(
                            intervalleMaximumMs,
                            intervalleMs + 10
                        );
                        break;

                    case sf::Keyboard::Key::Escape: // Quitter
                        fenetre.close();
                        break;

                    default:
                        break;
                }
            }
        }

        // Fin de simulation
        if (!enPause && !terminee && horloge.getElapsedTime().asMilliseconds() >= intervalleMs) {
            jeu.executerTour();
            terminee = jeu.estTermine();

            if (terminee) {
                enPause = true;
                std::cout << "Simulation terminee.\n";
            }

            horloge.restart();
        }

        fenetre.clear(grisC);
        GGrille(fenetre);
        Panneau(fenetre, police, static_cast<float>(largeurGrille), hauteurFenetre, enPause, terminee, intervalleMs);
        fenetre.display();
    }
}
