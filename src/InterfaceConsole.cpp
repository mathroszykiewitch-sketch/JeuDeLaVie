// Inclusions
#include "InterfaceConsole.hpp"
#include "Jeu.hpp"
#include "Fichier.hpp"

#include <iostream>
#include <string>

// Constructeur
// Initialisation linéaire car les paramètres sont des pointeurs ou des références
InterfaceConsole::InterfaceConsole(Jeu& jeu, const std::string& dossierSortie): jeu(jeu), dossierSortie(dossierSortie) {}

// Lancement de l'interface console
void InterfaceConsole::lancer() {

    // Création du dossier de sortie.
    if (!GestionFichier::creerDossier(dossierSortie)) {
        return;
    }

    std::cout << "\nDebut de la simulation console." << std::endl;

    std::string cheminFichier =(dossierSortie / "iteration_0.txt").string();

    // 
    if (!GestionFichier::sauvegarderGrille(jeu.getGrille(),cheminFichier)) {
        return;
    }

    std::cout << "Iteration 0 sauvegardee." << std::endl;

    // Execution du jeu tant que t_max et stable non atteints
    while (!jeu.estTermine()) {

        // Calcul et application de la matrice suivante
        jeu.executerTour();

        // Récupération du nombre d'itérations
        int iteration = jeu.getIteration();

        // Création du fichier
        cheminFichier =(dossierSortie /("iteration_" + std::to_string(iteration) + ".txt")).string();

        // Sauvegarde de la grille
        if (!GestionFichier::sauvegarderGrille(jeu.getGrille(),cheminFichier)) {
            std::cerr << "Arret : impossible de sauvegarder la grille."<< std::endl;
            return;
        }
        std::cout << "Iteration " << iteration << " sauvegardee." << std::endl;
    }

    // Affichage de la raison de l'arrêt de la simulation
    if (jeu.estStable()) {
        std::cout << "\nSimulation arretee : grille stable."<< std::endl;
    }
    else {
        std::cout << "\nSimulation arretee : nombre maximal "<< "d'iterations atteint."<< std::endl;
    }
    std::cout << "Resultats disponibles dans : " << dossierSortie.string()<< std::endl;
}