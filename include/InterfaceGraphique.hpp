#ifndef INTERFACE_GRAPHIQUE_HPP
#define INTERFACE_GRAPHIQUE_HPP

#include <SFML/Graphics.hpp>
#include <string>

#include "Interface.hpp"

class Jeu;

// Interface graphique SFML : elle affiche le jeu et gère les commandes clavier.
class InterfaceGraphique : public Interface {
private:
    Jeu& jeu;
    std::string cheminPolice;
    unsigned int tailleCellule;

    void dessinerTexte(sf::RenderWindow& fenetre, const sf::Font& police, const std::string& contenu, unsigned int taille, float x, float y, sf::Color couleur = sf::Color::White ) const;

    void dessinerGrille(sf::RenderWindow& fenetre) const;

    void dessinerPanneau( sf::RenderWindow& fenetre, const sf::Font& police, float positionX, unsigned int hauteur, bool enPause, bool terminee, int intervalleMs) const;

public:
    explicit InterfaceGraphique(Jeu& jeu, const std::string& cheminPolice = "fonts/arial.ttf", unsigned int tailleCellule = 15);

    void lancer() override;
};

#endif
