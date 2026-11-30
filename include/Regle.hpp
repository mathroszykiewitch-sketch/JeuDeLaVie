#ifndef REGLE_HPP
#define REGLE_HPP

class Regle {
public:
    virtual ~Regle() = default;

    // Détermine si une cellule doit être vivante au tour suivant 
    // en fonction de son état actuel et du nombre de ses voisins vivants
    virtual bool doitVivre(bool estActuellementVivant, int nbVoisins) const = 0;
};

#endif // REGLE_HPP