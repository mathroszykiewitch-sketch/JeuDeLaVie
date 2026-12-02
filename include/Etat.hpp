#ifndef ETAT_HPP
#define ETAT_HPP

// Remplace include, class nous prévient de l'existence de ces classes et évite les inclusions circulaires
// inclusion circulaire : quand un fichier A inclus un fichier B qui inclus lui même A
class Cellule;
class Grille;
class Regle;

// Classe abstraite représentant l'état de la cellule
class Etat {
public:
    virtual ~Etat() = default; // Destructeur virtuel (détruit correctement un objet à travers un pointeur)
    virtual bool estVivant() const = 0; // Méthode virtuelle vérifiant l'Etat de la cellule

    //Méthode virtuelle vérifiant l'état d'une cellule
    virtual void verifier(Cellule& cellule, const Grille& grille, int i, int j, Regle& regle) = 0; 
};

#endif