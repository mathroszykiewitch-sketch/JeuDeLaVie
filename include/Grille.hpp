#ifndef GRILLE_HPP
#define GRILLE_HPP

#include <vector>
#include <string>
#include "Cellule.hpp"

class Grille {
private:
    int m; // Nombre de lignes
    int n; // Nombre de colonnes
    std::vector<std::vector<Cellule>> matrice;
    std::vector<std::vector<Cellule>> tamponMatrice;

public:
    Grille(int lignes, int colonnes);

    int getM() const;
    int getN() const;

    Cellule& getCellule(int i, int j);
    const Cellule& getCellule(int i, int j) const;

    // Compte les voisins vivants autour d'une cellule (avec gestion toroïdale ou classique)
    int compterVoisinsVivants(int i, int j) const;

    // Prépare le tour (copie l'état dans le tampon ou initialise)
    void preparerTour();

    // Applique les changements du tampon vers la matrice principale
    void appliquerMiseAJour();

    // Sauvegarde la grille dans un fichier de sortie (pour le mode console)
    void sauvegarder(const std::string& chemin) const;
};

#endif // GRILLE_HPP