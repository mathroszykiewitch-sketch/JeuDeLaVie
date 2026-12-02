#ifndef REGLE_HPP
#define REGLE_HPP

// Classe abstraite avec une règle du jeu 
class Regle {
public:
    virtual ~Regle() = default; // Destructeur virtuel

    // Détermine si une cellule doit être vivante au tour suivant en fonction de son état actuel et du nombre de ses voisins vivants
    virtual bool doitVivre(bool estActuellementVivante, int nbVoisins) const = 0;
};

#endif // REGLE_HPP
