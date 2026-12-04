#ifndef JEU_HPP
#define JEU_HPP

#include <string> // Inclusion de string pour les chemins de fichiers.
#include <memory> // Inclusion de memory pour unique_ptr.

//Inclusion des classes Grilles et Règles
#include "Grille.hpp"
#include "Regle.hpp"

//Classe principale gérant la simulation
class Jeu {
private:
    Grille grille; //Grille contenant les cellules du jeu
    std::unique_ptr<Regle> regle; //Pointeur intelligent sur la règle
    int t;       // Itération actuelle
    int t_max;   // Nombre max d'itérations
    bool stable;

public:
    Jeu(int m, int n, std::unique_ptr<Regle> regleInitiale, int t_max); //Constructeur

    void chargerGrille(const std::string& cheminFichier); // Carge une grille depuis un fichier
    void executerTour(); //Exécute une itération
    bool estTermine() const; // indique si t_max est atteint
    const Grille& getGrille() const; //Retourne une référence vers la grille

    void executerModeConsole(const std::string& dossierSortie); // Mode console
    void executerModeGraphique(); // Mode graphique
};
#endif