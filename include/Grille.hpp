#ifndef GRILLE_HPP
#define GRILLE_HPP

// Inclusions
#include <vector>

#include "Cellule.hpp"

class Regle;

// CLasse gérant la grille
class Grille {
private:
    int m; // lignes
    int n; // colonnes
    std::vector<std::vector<Cellule>> matrice; // Matrice 
    std::vector<std::vector<Cellule>> tamponMatrice; // Matrice tampon

public:
    Grille(int m, int n); // Constructeur

    // Getteurs récupérant les dimensions
    int getM() const;
    int getN() const;

    Cellule& getCellule(int i, int j); // Retourne une référence modiifiable
    const Cellule& getCellule(int i, int j) const; // Retourne une référence

    int compterVoisinsVivants(int i, int j) const; // Comptage des voisins
    bool preparerTour(Regle& regle); // Application de la règle
    void appliquerMiseAJour(); // Mise à jour des valeurs
};

#endif