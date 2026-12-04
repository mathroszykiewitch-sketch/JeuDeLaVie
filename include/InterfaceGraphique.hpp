#ifndef INTERFACE_GRAPHIQUE_HPP
#define INTERFACE_GRAPHIQUE_HPP

// Inclusions
#include <SFML/Graphics.hpp>
#include <string>

#include "Interface.hpp"

class Jeu;

// Interface graphique SFML : elle affiche le jeu et gère les commandes clavier.
class InterfaceGraphique : public Interface {
private:
    Jeu& jeu; // Jeu
    std::string cheminPolice; // Récupération de la police
    unsigned int tailleCellule; // Taille d'une cellule

    // Ecriture des instructions
    void Texte(sf::RenderWindow& fenetre, const sf::Font& police, const std::string& contenu, unsigned int taille, float x, float y, sf::Color couleur = sf::Color::White ) const;

    // Dessin de la grille
    void GGrille(sf::RenderWindow& fenetre) const;

    // Dessin du panneau
    void Panneau( sf::RenderWindow& fenetre, const sf::Font& police, float positionX, unsigned int hauteur, bool enPause, bool terminee, int intervalleMs) const;

public:
    explicit InterfaceGraphique(Jeu& jeu, const std::string& cheminPolice = "fonts/arial.ttf", unsigned int tailleCellule = 25); // Constructeur

    void lancer() override;
};

#endif
