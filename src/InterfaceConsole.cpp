#include "InterfaceConsole.hpp"
#include "Jeu.hpp"
#include "Fichier.hpp"

#include <iostream>
#include <string>

InterfaceConsole::InterfaceConsole(Jeu& jeu, const std::string& dossierSortie)
    : jeu(jeu), dossierSortie(dossierSortie) {
}

void InterfaceConsole::lancer() {

    // Création du dossier de sortie.
    if (!GestionFichier::creerDossier(dossierSortie)) {
        return;
    }

    std::cout << "\nDebut de la simulation console."
              << std::endl;

    // Sauvegarde de la génération initiale.
    std::string cheminFichier =
        (dossierSortie / "iteration_0.txt").string();

    if (!GestionFichier::sauvegarderGrille(
        jeu.getGrille(),
        cheminFichier
    )) {
        return;
    }

    std::cout << "Iteration 0 sauvegardee."
              << std::endl;

    // Exécution des générations suivantes.
    while (!jeu.estTermine()) {

        jeu.executerTour();

        int iteration = jeu.getIteration();

        cheminFichier =
            (dossierSortie /
            ("iteration_" + std::to_string(iteration) + ".txt")
            ).string();

        if (!GestionFichier::sauvegarderGrille(
            jeu.getGrille(),
            cheminFichier
        )) {
            std::cerr << "Arret : impossible de sauvegarder la grille."
                      << std::endl;
            return;
        }

        std::cout << "Iteration "
                  << iteration
                  << " sauvegardee."
                  << std::endl;
    }

    // Affichage du résultat final.
    if (jeu.estStable()) {

        std::cout << "\nSimulation arretee : grille stable."
                  << std::endl;
    }
    else {

        std::cout << "\nSimulation arretee : nombre maximal "
                  << "d'iterations atteint."
                  << std::endl;
    }

    std::cout << "Resultats disponibles dans : "
              << dossierSortie.string()
              << std::endl;
}