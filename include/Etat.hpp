#ifndef ETAT_HPP
#define ETAT_HPP

// Inclusions
class Cellule;
class Grille;
class Regle;

// Classe abstraite gérant les états d'une cellule
class Etat {
public:
    virtual ~Etat() = default; // Destructeur
    virtual bool estVivant() const = 0; // Donne l'état d'une cellule
    virtual void verifier(Cellule& cellule, const Grille& grille, int i, int j, Regle& regle) = 0; // Vérifie l'état d'une cellule
};

#endif