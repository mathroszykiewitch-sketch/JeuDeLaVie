#ifndef CELLULE_HPP
#define CELLULE_HPP

// Inclusions
#include <memory> 
#include "Etat.hpp" 

class Grille;
class Regle;

// Classe chargé de gérer les cellules 
class Cellule {
private:
    int i; //ligne
    int j; // colonne
    std::unique_ptr<Etat> etat; // etat

public:
    Cellule(int i, int j, std::unique_ptr<Etat> initialEtat); //Constructeur
    ~Cellule() = default; // Destructeur

    Cellule(Cellule&&) noexcept = default; // Création d'une cellule
    Cellule& operator=(Cellule&&) noexcept = default; // Remplacement d'une cellule

    // Interdire la copie 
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