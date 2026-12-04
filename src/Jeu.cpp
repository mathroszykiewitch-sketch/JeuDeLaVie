//Inclusion
#include "Jeu.hpp"
#include "Vivant.hpp"
#include "Mort.hpp"
#include "Grille.hpp"
#include <fstream> //Inclusion pour lire les fichiers
#include <iostream> //Inclusion pour afficher des messages
#include <filesystem> //Inclusion pour gérer les fichiers
#include <thread> //Inclusion pour
#include <chrono> // Inclusion pour gérer le temps

//Constructeur
Jeu::Jeu(int m, int n, std::unique_ptr<Regle> regleInitiale, int t_max)
    : grille(m, n) {

    this->regle = std::move(regleInitiale);
    this->t = 0;
    this->t_max = t_max;
    this->stable = false;
}

//Renvoie la grille du jeu
const Grille& Jeu::getGrille() const {
    return grille;
}

//Vérifie que le jeu est terminé (t = t_max) ou si la matrice ne change plus
// Vérifie si le jeu est terminé
bool Jeu::estTermine() const {
    return t >= t_max || stable;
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

// Exécute une itération du jeu
void Jeu::executerTour() {

    // Calculer la prochaine génération et vérifier sa stabilité
    bool changement = grille.preparerTour(*regle);

    // Appliquer les changements
    grille.appliquerMiseAJour();

    // Incrémenter le nombre d'itérations
    t++;

    // Si aucune cellule n'a changé, la grille est stable
    if (!changement) {

        stable = true;

        std::cout << "La grille est stable à l'iteration "
                  << t << "." << std::endl;
    }
}

//Jeu en mode console
// Jeu en mode console
void Jeu::executerModeConsole(const std::string& dossierSortie) {

    // Création du dossier de sortie
    std::filesystem::create_directories(dossierSortie);

    // Sauvegarder la grille initiale
    std::string cheminFichier =
        dossierSortie + "/iteration_0.txt";

    grille.sauvegarder(cheminFichier);

    std::cout << "Iteration 0 sauvegardee." << std::endl;

    // Exécuter les générations suivantes
    while (!estTermine()) {

        executerTour();

        // Sauvegarder la nouvelle génération
        cheminFichier =
            dossierSortie + "/iteration_" + std::to_string(t) + ".txt";

        grille.sauvegarder(cheminFichier);

        std::cout << "Iteration " << t
                  << " sauvegardee." << std::endl;
    }

    if (stable) {
        std::cout << "\nSimulation arretee : grille stable." << std::endl;
    }
    else {
        std::cout << "\nSimulation arretee : nombre maximal "
                  << "d'iterations atteint." << std::endl;
    }
}

void Jeu::executerModeGraphique() {
    // Affiche un message de lancement
    std::cout << "Lancement du mode graphique SFML..." << std::endl;
}
