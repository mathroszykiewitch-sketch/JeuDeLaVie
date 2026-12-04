#ifndef JEU_HPP
#define JEU_HPP

// Inclusion
#include <string> 
#include <memory> 

#include "Grille.hpp"
#include "Regle.hpp"

// Classe gérant le déroulement du jeu
class Jeu {
private:
    Grille grille; // Grille 
    std::unique_ptr<Regle> regle; // Règles
    int t;       // Itération 
    int t_max;   // Nombre max d'itérations
    bool stable; // stabilité du système

public:
    Jeu(int m, int n, std::unique_ptr<Regle> regleInitiale, int t_max); //Constructeur

    void executerTour(); //Exécute une itération

    bool estTermine() const; // indique si t_max est atteint
    bool estStable() const; // indique si la grille est stable

    Grille& getGrille(); // Modifie la grille
    const Grille& getGrille() const; //Retourne une référence vers la grille

    int getIteration() const; // Récupère les itérations
};
#endif
