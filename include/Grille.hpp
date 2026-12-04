#ifndef GRILLE_HPP
#define GRILLE_HPP

#include <vector> // Inclusion de vector pour stocker les cellules
#include <string> // Inclusion de string pour manipuler les chemins de fichiers.
#include "Cellule.hpp"

class Regle;

//Classe représentant la grille du jeu
class Grille {
private:
    int m; // Nombre de lignes
    int n; // Nombre de colonnes
    std::vector<std::vector<Cellule>> matrice; // Matrice contenant les cellules
    std::vector<std::vector<Cellule>> tamponMatrice; //Matrice temporaire 

public:
    Grille(int m, int n); // Constructeur

    //Getters récupèrant le nombre de ligne ou colonne
    int getM() const;
    int getN() const;

    Cellule& getCellule(int i, int j); //Référence accédant à la cellule sans copie
    const Cellule& getCellule(int i, int j) const; //Lis une cellule sans la modifier

    // Compte les voisins vivants autour d'une cellule
    int compterVoisinsVivants(int i, int j) const;

    // Prépare le tour du jeu
    bool preparerTour(Regle& regle);

    // Applique les changements du tampon vers la matrice principale
    void appliquerMiseAJour();

    // Sauvegarde la grille dans un fichier de sortie (pour le mode console)
    void sauvegarder(const std::string& chemin) const;
};

#endif // GRILLE_HPP
