#ifndef CELLULE_HPP
#define CELLULE_HPP

#include <memory>
#include "Etat.hpp"

class Grille;
class Regle;

class Cellule {
private:
    int i;
    int j;
    std::unique_ptr<Etat> etat;

public:
    Cellule(int pi, int pj, Etat* initialEtat);
    ~Cellule() = default;

    // Autoriser le déplacement (Move) pour les vecteurs
    Cellule(Cellule&&) noexcept = default;
    Cellule& operator=(Cellule&&) noexcept = default;

    // Interdire la copie (car unique_ptr n'est pas copiable)
    Cellule(const Cellule&) = delete;
    Cellule& operator=(const Cellule&) = delete;

    int getI() const;
    int getJ() const;
    
    void setEtat(Etat* nouvelEtat);
    Etat* getEtat() const;

    bool estVivante() const;
    void verifierEtat(const Grille& grille, int i, int j, Regle& regle);
};

#endif // CELLULE_HPP