#ifndef VIVANT_HPP
#define VIVANT_HPP

#include "Etat.hpp" // inclusion de la classe mère abstraite

// La classe Vivant hérite de la classe Etat
class Vivant : public Etat {
public:
    // Redéfinition de la méthode de vérification selon les règles du jeu
    void verifier(Cellule& cellule, const Grille& grille, int i, int j, Regle& regle) override;
    
    // Redéfinition de la méthode indiquant l'état
    bool estVivant() const override;
};

#endif 
