#ifndef ETAT_HPP
#define ETAT_HPP

class Cellule;
class Grille;
class Regle;

class Etat {
public:
    virtual ~Etat() = default;
    virtual void verifier(Cellule& cellule, const Grille& grille, int i, int j, Regle& regle) = 0;
    virtual bool estVivant() const = 0;
};

#endif

