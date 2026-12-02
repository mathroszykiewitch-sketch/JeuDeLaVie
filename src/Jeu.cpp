//Inclusion
#include "Jeu.hpp"
#include "Vivant.hpp"
#include "Mort.hpp"
#include "Grille.hpp"
#include <fstream> //Inclusion pour lire les fichiers
#include <iostream> //Inclusion pour afficher des messages
#include <thread> //Inclusion pour
#include <chrono> // Inclusion pour gérer le temps

//Constructeur
Jeu::Jeu(int m, int n, std::unique_ptr<Regle> regleInitiale, int t_max) {
    this->grille = Grille(m, n);
    this->regle = std::move(regleInitiale);
    this->t = 0;
    this->t_max = t_max;
}

//Renvoie la grille du jeu
const Grille& Jeu::getGrille() const {
    return grille;
}

//Vérifie que le jeu est terminé (t = t_max)
bool Jeu::estTermine() const {
    return t >= t_max;
}

//Charge une grille depuis un fichuier
void Jeu::chargerGrille(const std::string& cheminFichier) {

    //ouvre le fichier en lecture
    std::ifstream fichier(cheminFichier);
    if (fichier.is_open()) { //Vérifie que le fichier est ouvert
        int m, n; //Variables dimensionnant la matrice
        fichier >> m >> n; //Lecture des dimensions

        //Parcourt les lignes sans dépasser la taille
        for (int i = 0; i < m && i < grille.getM(); ++i) {

            //Parcourt les colonnes sans dépasser la taille
            for (int j = 0; j < n && j < grille.getN(); ++j) {
                int etatVal; //Variable reçevant la valeur de la cellule
                fichier >> etatVal; //Lecture de la valeur dans le fichier
                if (etatVal == 1) { 
                    grille.getCellule(i, j).setEtat(new Vivant()); //Si 1 alors Vivant 
                } else {
                    grille.getCellule(i, j).setEtat(new Mort()); //Si 2 alors Mort
                }
            }
        }
        fichier.close(); //Fermeture du fichier
    } else {
        std::cerr << "Erreur d'ouverture du fichier de configuration !" << std::endl; //erreur
    }
}

//Execute un jeu
void Jeu::executerTour() {

    //Copie les états dans la matrice actuelle
    grille.preparerTour();

    // Parcourt toutes les lignes
    for (int i = 0; i < grille.getM(); ++i) {
        // Parcourt toutes les colonnes
        for (int j = 0; j < grille.getN(); ++j) {
            // Vérification de l'état suivant de chaque cellule
            grille.getCellule(i, j).verifierEtat(grille, i, j, *regle);
        }
    }

    grille.appliquerMiseAJour(); //Affichage des nouvelles valeurs
    t++; //Ajout d'une itération
}

//Jeu en mode console
void Jeu::executerModeConsole(const std::string& dossierSortie) {

    //Continu tant que le jeu n'est pas finit
    while (!estTermine()) {
        //Crée un fichier de sortie pour chaque itération 
        std::string cheminFichier = dossierSortie + "/itération_" + std::to_string(t) + ".txt";
        grille.sauvegarder(cheminFichier); //Sauvegarde de l'itération actuelle
        executerTour(); //Execute le tour suivant
        std::cout << "Itération " << t << " exécuté et sauvegardé." << std::endl; //Affiche un message dans la console
    }
}

void Jeu::executerModeGraphique() {
    // Affiche un message de lancement
    std::cout << "Lancement du mode graphique SFML..." << std::endl;
}
