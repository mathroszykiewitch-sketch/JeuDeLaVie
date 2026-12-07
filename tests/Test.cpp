// Inclusion
#include <iostream>
#include <fstream>
#include <filesystem>
#include <memory>
#include <string>

#include "Jeu.hpp"
#include "Grille.hpp"
#include "Cellule.hpp"
#include "RegleConway.hpp"
#include "Vivant.hpp"
#include "Mort.hpp"
#include "Fichier.hpp"

// Compteurs 
int totalTests = 0;
int testsReussis = 0;

// Verifie si la condition est remplie ou non
void verifier(bool condition, const std::string& message) {

    totalTests++;

    if (condition) {
        testsReussis++;
        std::cout << "OK " << message << std::endl;
    }
    else {
        std::cout << "ECHEC " << message << std::endl;
    }
}

// Méthode faisant naître une cellule
void rendreVivante(Grille& grille, int i, int j) {
    grille.getCellule(i, j).setEtat(std::make_unique<Vivant>());
}

// Methode faisant mourir une cellule
void rendreMorte(Grille& grille, int i, int j) {
    grille.getCellule(i, j).setEtat(std::make_unique<Mort>());
}

// Test sur les Règles de Conway
void testerReglesConway() {

    std::cout << "\n___ TEST DES REGLES DE CONWAY ___\n";

    RegleConway regle;

    verifier(regle.doitVivre(false, 3), "Une cellule morte avec 3 voisins nait.");
    verifier(regle.doitVivre(true, 2), "Une cellule vivante avec 2 voisins survit.");
    verifier(regle.doitVivre(true, 3), "Une cellule vivante avec 3 voisins survit.");
    verifier(!regle.doitVivre(true, 1), "Une cellule vivante avec 1 voisin meurt.");
    verifier(!regle.doitVivre(true, 4), "Une cellule vivante avec 4 voisins meurt.");
    verifier(!regle.doitVivre(false, 2), "Une cellule morte avec 2 voisins reste morte.");
}

// Test Oscillateur
void testerEvolutionOscillateur() {

    std::cout << "\n___ TEST DE L'OSCILLATEUR ___\n";

    Jeu jeu(5, 5, std::make_unique<RegleConway>(), 10);

    Grille& grille = jeu.getGrille();

    // Matrice
    rendreVivante(grille, 2, 1);
    rendreVivante(grille, 2, 2);
    rendreVivante(grille, 2, 3);

    jeu.executerTour(); // 1er itération

    verifier(grille.getCellule(1, 2).estVivante() && grille.getCellule(2, 2).estVivante() && grille.getCellule(3, 2).estVivante(), "L'oscillateur devient vertical apres une iteration.");
    verifier(!grille.getCellule(2, 1).estVivante() && !grille.getCellule(2, 3).estVivante(), "Les anciennes cellules horizontales disparaissent.");

    jeu.executerTour(); // 2e itération

    verifier(grille.getCellule(2, 1).estVivante() && grille.getCellule(2, 2).estVivante() && grille.getCellule(2, 3).estVivante(), "L'oscillateur retrouve sa configuration initiale.");
}

// Test de stabilité
void testerDetectionStabilite() {

    std::cout << "\n___ TEST DE LA STABILITE ___\n";

    Jeu jeu( 5, 5, std::make_unique<RegleConway>(), 20);

    Grille& grille = jeu.getGrille();

    // Matrice
    rendreVivante(grille, 1, 1);
    rendreVivante(grille, 1, 2);
    rendreVivante(grille, 2, 1);
    rendreVivante(grille, 2, 2);

    jeu.executerTour();

    verifier(jeu.estStable(), "Le bloc 2x2 est detecte comme stable.");
    verifier(jeu.estTermine(), "Le jeu s'arrete lorsque la grille est stable.");
    verifier(jeu.getIteration() == 1, "La detection de stabilite intervient apres une iteration.");
}

// Test de max itération
void testerArretNombreIterations() {

    std::cout << "\n___ TEST DU NOMBRE MAXIMAL D'ITERATIONS ___\n";

    Jeu jeu(5, 5, std::make_unique<RegleConway>(), 1);

    Grille& grille = jeu.getGrille();

    // Matrice
    rendreVivante(grille, 2, 1);
    rendreVivante(grille, 2, 2);
    rendreVivante(grille, 2, 3);

    jeu.executerTour();

    verifier(jeu.getIteration() == 1, "Le compteur d'iterations atteint 1.");
    verifier(jeu.estTermine(), "Le jeu s'arrete au nombre maximal d'iterations.");
    verifier(!jeu.estStable(), "L'arret par limite ne signifie pas que la grille est stable.");
}

// Test Grille Vide
void testerGrilleVideStable() {

    std::cout << "\n___ TEST D'UNE GRILLE VIDE ___\n";

    Jeu jeu(5, 5, std::make_unique<RegleConway>(), 10);

    jeu.executerTour();

    verifier(jeu.estStable(), "Une grille vide est detectee comme stable.");
    verifier(jeu.estTermine(), "Une grille vide entraine l'arret du jeu.");
}

// Gestion des fichiers
void testerGestionFichiers() {

    std::cout << "\n___ TEST DE GESTION DES FICHIERS ___\n";

    namespace fs = std::filesystem;

    const fs::path dossier = fs::temp_directory_path() / "jeu_de_la_vie_tests";
    const fs::path fichierValide = dossier / "grille_valide.txt";
    const fs::path fichierSauvegarde = dossier / "grille_sauvegardee.txt";
    const fs::path fichierInvalide = dossier / "grille_invalide.txt";

    verifier(GestionFichier::creerDossier(dossier), "Creation du dossier de tests.");

    // Matrice fichier valide
    {
        std::ofstream fichier(fichierValide);

        fichier << "3 3\n";
        fichier << "0 1 0\n";
        fichier << "1 1 1\n";
        fichier << "0 1 0\n";
    }

    Grille grille(3, 3);

    verifier(GestionFichier::chargerGrille(grille, fichierValide.string()),"Chargement d'une grille valide.");
    verifier(grille.getCellule(1, 1).estVivante(), "Les cellules du fichier sont correctement chargees.");
    verifier(GestionFichier::sauvegarderGrille(grille, fichierSauvegarde.string()), "Sauvegarde d'une grille.");

    Grille grilleRechargee(3, 3);

    bool chargementReussi = GestionFichier::chargerGrille(grilleRechargee, fichierSauvegarde.string()        );
    bool identiques = true;

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {

            if (grille.getCellule(i, j).estVivante() != grilleRechargee.getCellule(i, j).estVivante()) {
                identiques = false;
            }
        }
    }

    verifier(chargementReussi && identiques, "Une grille sauvegardee peut etre rechargee correctement.");

    // Matrice fichier invalide
    {
        std::ofstream fichier(fichierInvalide);

        fichier << "3 3\n";
        fichier << "0 1 0\n";
        fichier << "1 5 1\n";
        fichier << "0 1 0\n";
    }

    rendreVivante(grille, 0, 0);

    bool resultatInvalide = GestionFichier::chargerGrille(grille, fichierInvalide.string());

    verifier(!resultatInvalide, "Un fichier contenant une valeur invalide est refuse.");
    verifier(grille.getCellule(0, 0).estVivante(),"Un chargement invalide ne modifie pas la grille existante.");

    fs::remove_all(dossier);
}

// --------------------------------------------------
// PROGRAMME PRINCIPAL DES TESTS
// --------------------------------------------------

int main() {

    std::cout << "____________________________________\n";
    std::cout << "       TESTS JEU DE LA VIE\n";
    std::cout << "____________________________________\n";

    testerReglesConway();
    testerEvolutionOscillateur();
    testerDetectionStabilite();
    testerArretNombreIterations();
    testerGrilleVideStable();
    testerGestionFichiers();

    std::cout << "\n____________________________________\n";
    std::cout << "RESULTATS DES TESTS\n";
    std::cout << "____________________________________\n";

    std::cout << "Tests reussis : " << testsReussis << "/" << totalTests << std::endl;

    if (testsReussis == totalTests) {
        std::cout << "Tous les tests sont valides !\n";
        return 0;
    }

    std::cout << "Certains tests ont echoue.\n";
    return 1;
}