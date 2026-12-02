#ifndef MORT_HPP
#define MORT_HPP

#include "Etat.hpp" // inclusion de la classa mère abstraite 

// La classe Mort hérite de la classe abstraite Etat
class Mort : public Etat {
public:
    // Redéfinition de la méthode de vérification selon les règles du jeu
    void verifier(Cellule& cellule, const Grille& grille, int i, int j, Regle& regle) override;
    
    // Redéfinition de la méthode indiquant l'état
    bool estVivant() const override;
};

#endif 