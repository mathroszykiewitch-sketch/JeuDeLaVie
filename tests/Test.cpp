// Inclusions
#include <iostream>
#include <fstream>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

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

void verifier(bool condition, const std::string& message){
    ++totalTests;

    if (condition){
        ++testsReussis;
        std::cout << "[OK]     " << message << '\n';
    }
    else    {
        std::cout << "[ECHEC]  " << message << '\n';
    }
}

void afficherTitre(const std::string& titre){
    std::cout << "\n";
    std::cout << "____________________________________________________________\n";
    std::cout << " " << titre << '\n';
    std::cout << "____________________________________________________________\n";
}

// Cellule nait
void rendreVivante(Grille& grille, int ligne, int colonne) {
    grille.getCellule(ligne, colonne)
        .setEtat(std::make_unique<Vivant>());
}

// Cellule meurt
void rendreMorte(Grille& grille, int ligne, int colonne) {
    grille.getCellule(ligne, colonne)
        .setEtat(std::make_unique<Mort>());
}

// Initialise une grille à partir d'une matrice de 0 et de 1.
void initialiserGrille(Grille& grille, const std::vector<std::vector<int>>& configuration){
    for (std::size_t i = 0; i < configuration.size(); ++i){
        for (std::size_t j = 0; j < configuration[i].size(); ++j){
            if (configuration[i][j] == 1){
                rendreVivante(grille, static_cast<int>(i), static_cast<int>(j));
            }
            else{
                rendreMorte(grille, static_cast<int>(i), static_cast<int>(j));
            }
        }
    }
}


// Teste l'évolution d'une configuration pendant un nombre précis de générations, puis compare le résultat attendu.
void testerEvolution(const std::string& nomTest, const std::vector<std::vector<int>>& grilleInitiale, const std::vector<std::vector<int>>& grilleAttendue, int nombreIterations){
    
    if (nombreIterations < 0){
        verifier(false, nomTest + " : nombre d'iterations invalide.");
        return;
    }

    if (grilleInitiale.empty() || grilleInitiale.front().empty()){
        verifier(false, nomTest + " : grille initiale vide.");
        return;
    }

    const int lignes = static_cast<int>(grilleInitiale.size());
    const int colonnes = static_cast<int>(grilleInitiale.front().size());

    if (static_cast<int>(grilleAttendue.size()) != lignes){
        verifier(false, nomTest + " : dimensions incompatibles.");
        return;
    }

    for (int i = 0; i < lignes; ++i){
        if (static_cast<int>(grilleInitiale[i].size()) != colonnes || static_cast<int>(grilleAttendue[i].size()) != colonnes){
            verifier(false, nomTest + " : dimensions incompatibles.");
            return;
        }

        for (int j = 0; j < colonnes; ++j)
        {
            const int valeurInitiale = grilleInitiale[i][j];
            const int valeurAttendue = grilleAttendue[i][j];

            if ((valeurInitiale != 0 && valeurInitiale != 1) ||(valeurAttendue != 0 && valeurAttendue != 1)){
                verifier(false, nomTest + " : valeur invalide.");
                return;
            }
        }
    }

    Grille grille(lignes, colonnes);
    RegleConway regle;

    initialiserGrille(grille, grilleInitiale);

    for (int iteration = 0; iteration < nombreIterations; ++iteration){
        grille.preparerTour(regle);
        grille.appliquerMiseAJour();
    }

    bool resultatCorrect = true;

    for (int i = 0; i < lignes; ++i){
        for (int j = 0; j < colonnes; ++j) {
            const bool celluleObtenue = grille.getCellule(i, j).estVivante();

            const bool celluleAttendue =  grilleAttendue[i][j] == 1;

            if (celluleObtenue != celluleAttendue){
                resultatCorrect = false;
            }
        }
    }

    verifier( resultatCorrect, nomTest + " (" + std::to_string(nombreIterations) + " generation(s)).");
}

// Test Générique
void testerConfigurationsGeneriques()
{
    afficherTitre("TESTS GENERIQUES D'EVOLUTION");

     const std::vector<std::vector<int>> oscillateurHorizontal = {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0}
    };

    const std::vector<std::vector<int>> oscillateurVertical = {
        {0, 0, 0, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 0, 0, 0}
    };

    const std::vector<std::vector<int>> blocStable = {
        {0, 0, 0, 0},
        {0, 1, 1, 0},
        {0, 1, 1, 0},
        {0, 0, 0, 0}
    };

    const std::vector<std::vector<int>> grilleVide = {
        {0, 0, 0},
        {0, 0, 0},
        {0, 0, 0}
    };

    const std::vector<std::vector<int>> celluleIsolee = {
        {0, 0, 0},
        {0, 1, 0},
        {0, 0, 0}
    };

    // Oscillateur
    testerEvolution("Oscillateur horizontal vers vertical", oscillateurHorizontal, oscillateurVertical, 1);
    testerEvolution("Oscillateur retrouve sa configuration initiale",  oscillateurHorizontal, oscillateurHorizontal, 2);

    // Stabilité
    testerEvolution("Bloc 2x2 conserve sa configuration", blocStable, blocStable, 5);
    testerEvolution("Grille vide reste vide", grilleVide, grilleVide, 3);

    // Cellule isolée
    testerEvolution("Cellule isolee disparait", celluleIsolee, grilleVide, 1);
}

// Règles de Conway
void testerReglesConway() {
    afficherTitre("TESTS DES REGLES DE CONWAY");

    RegleConway regle;

    verifier(regle.doitVivre(false, 3), "Naissance avec exactement trois voisins.");
    verifier(regle.doitVivre(true, 2), "Survie avec deux voisins.");
    verifier( regle.doitVivre(true, 3), "Survie avec trois voisins.");
    verifier(!regle.doitVivre(true, 1), "Mort par sous-population.");
    verifier(!regle.doitVivre(true, 4), "Mort par surpopulation.");
    verifier(!regle.doitVivre(false, 2), "Absence de naissance avec deux voisins.");
}

// Comportement
void testerComportementJeu() {
    afficherTitre("TESTS DU COMPORTEMENT DU MOTEUR");

    // Stabilité
    {
        Jeu jeu(5, 5, std::make_unique<RegleConway>(), 20);

        Grille& grille = jeu.getGrille();

        rendreVivante(grille, 1, 1);
        rendreVivante(grille, 1, 2);
        rendreVivante(grille, 2, 1);
        rendreVivante(grille, 2, 2);

        jeu.executerTour();

        verifier(jeu.estStable(), "Detection d'un bloc stable.");
        verifier(jeu.estTermine(), "Arret automatique lorsque la grille est stable.");
        verifier(jeu.getIteration() == 1, "Compteur correct apres detection de stabilite.");
    }

    // Oscillateur
    {
        Jeu jeu(5, 5, std::make_unique<RegleConway>(), 10);

        Grille& grille = jeu.getGrille();

        rendreVivante(grille, 2, 1);
        rendreVivante(grille, 2, 2);
        rendreVivante(grille, 2, 3);

        jeu.executerTour();
        jeu.executerTour();

        verifier(!jeu.estStable(), "Un oscillateur periodique n'est pas considere comme stable.");
        verifier(!jeu.estTermine(), "Un oscillateur continue avant la limite d'iterations.");
        verifier(jeu.getIteration() == 2, "Compteur correct apres deux generations de l'oscillateur.");
    }

    // Itération max
    {
        Jeu jeu(5, 5, std::make_unique<RegleConway>(), 1);

        Grille& grille = jeu.getGrille();

        rendreVivante(grille, 2, 1);
        rendreVivante(grille, 2, 2);
        rendreVivante(grille, 2, 3);

        jeu.executerTour();

        verifier(jeu.getIteration() == 1, "Compteur atteint la limite maximale.");
        verifier(jeu.estTermine(), "Arret du jeu lorsque t_max est atteint." );
        verifier(!jeu.estStable(), "Arret par limite sans stabilite de la grille.");
    }
}

// Gestion des Fichiers
void testerGestionFichiers() {
    afficherTitre("TESTS DE GESTION DES FICHIERS");

    namespace fs = std::filesystem;

    const fs::path dossier = fs::temp_directory_path() / "jeu_de_la_vie_tests";
    const fs::path fichierValide =  dossier / "grille_valide.txt";
    const fs::path fichierSauvegarde = dossier / "grille_sauvegardee.txt";
    const fs::path fichierInvalide =  dossier / "grille_invalide.txt";

    // Création du dossier temporaire
    verifier(GestionFichier::creerDossier(dossier), "Creation du dossier temporaire.");

    // Fichier valide
    {
        std::ofstream fichier(fichierValide);

        fichier << "3 3\n";
        fichier << "0 1 0\n";
        fichier << "1 1 1\n";
        fichier << "0 1 0\n";
    }

    Grille grille(3, 3);

    const bool chargementReussi =  GestionFichier::chargerGrille(grille, fichierValide.string());

    verifier(chargementReussi, "Chargement d'une grille valide.");
    verifier(grille.getCellule(1, 1).estVivante(), "Lecture correcte des cellules du fichier.");

    const bool sauvegardeReussie =  GestionFichier::sauvegarderGrille(grille, fichierSauvegarde.string());

    verifier(sauvegardeReussie, "Sauvegarde d'une grille.");

    Grille grilleRechargee(3, 3);

    const bool rechargementReussi = GestionFichier::chargerGrille(grilleRechargee, fichierSauvegarde.string());

    bool grillesIdentiques = true;

    for (int i = 0; i < 3; ++i){
        for (int j = 0; j < 3; ++j){
            if (grille.getCellule(i, j).estVivante() != grilleRechargee.getCellule(i, j).estVivante()){
                grillesIdentiques = false;
            }
        }
    }

    verifier(rechargementReussi && grillesIdentiques, "Rechargement identique a la grille sauvegardee." );

    // Fichier invalide
    {
        std::ofstream fichier(fichierInvalide);

        fichier << "3 3\n";
        fichier << "0 1 0\n";
        fichier << "1 5 1\n";
        fichier << "0 1 0\n";
    }

    rendreVivante(grille, 0, 0);

    const bool chargementInvalide = GestionFichier::chargerGrille(grille, fichierInvalide.string());

    verifier(!chargementInvalide, "Rejet d'un fichier contenant une valeur invalide.");
    verifier(grille.getCellule(0, 0).estVivante(), "La grille reste intacte apres un chargement invalide.");

    fs::remove_all(dossier);
}

// Affichage
void afficherResultats(){
    afficherTitre("BILAN DES TESTS");

    const int testsEchoues = totalTests - testsReussis;

    std::cout << "Nombre de tests : " << totalTests << '\n';
    std::cout << "Tests reussis   : " << testsReussis << '\n';
    std::cout << "Tests echoues   : " << testsEchoues << '\n';

    if (testsEchoues == 0){
        std::cout << "\nTous les tests sont valides !\n";
    }
    else{
        std::cout << "\nCertains tests ont echoue.\n";
    }
}

int main()
{
    std::cout << "\n";
    std::cout << "____________________________________________________________\n";
    std::cout << "                   TESTS JEU DE LA VIE                      \n";
    std::cout << "____________________________________________________________\n";

    testerReglesConway();
    testerConfigurationsGeneriques();
    testerComportementJeu();
    testerGestionFichiers();
    afficherResultats();

    return (testsReussis == totalTests) ? 0 : 1;
}