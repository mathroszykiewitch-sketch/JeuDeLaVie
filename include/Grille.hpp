#ifndef GRILLE_HPP
#define GRILLE_HPP

#include <vector>
#include "Cellule.hpp"

class Regle;

class Grille {

private:

    int m;
    int n;
    std::vector<std::vector<Cellule>> matrice;
    std::vector<std::vector<Cellule>> tamponMatrice;

public:

    Grille(int m, int n);

    // Dimensions.
    int getM() const;

    int getN() const;

    // Accès aux cellules.
    Cellule& getCellule(int i, int j);

    const Cellule& getCellule(int i, int j) const;

    // Calcul des voisins.
    int compterVoisinsVivants(int i, int j) const;

    // Évolution.
    bool preparerTour(Regle& regle);

    void appliquerMiseAJour();
};

#endif