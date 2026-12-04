#ifndef CELLULE_HPP
#define CELLULE_HPP

#include <memory> //inclusion de la mémoire pour utiliser unique_ptr
#include "Etat.hpp" // inclusion de la classe etat

//Remplace include pour éviter l'inclusion circulaire
class Grille;
class Regle;

class Cellule {
private:
    int i; //coordonnée de la ligne
    int j; // coordonnée de la colonne
    std::unique_ptr<Etat> etat; // pointeur unique et intelligent contenant l'état de la cellule

public:
    Cellule(int i, int j, std::unique_ptr<Etat> initialEtat); //Constructeur
    ~Cellule() = default; // Destructeur

    // Autoriser le déplacement pour les vecteurs
    Cellule(Cellule&&) noexcept = default;
    Cellule& operator=(Cellule&&) noexcept = default;

    // Interdire la copie (unique_ptr n'est pas copiable)
    Cellule(const Cellule&) = delete;
    Cellule& operator=(const Cellule&) = delete;

    //Getters pour les coordonnées
    int getI() const;
    int getJ() const;
    
    void setEtat(std::unique_ptr<Etat> nouvelEtat); //Remplace l'état actuel de la cellule
    Etat* getEtat() const; //Retourne un pointeur vers l'état actuel

    bool estVivante() const; //Permet de connaitre l'etat de la cellule
    void verifierEtat(const Grille& grille, int i, int j, Regle& regle); //Verification de l'état futur
};

#endif