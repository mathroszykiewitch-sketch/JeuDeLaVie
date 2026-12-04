#include <SFML/Graphics.hpp>
#include <memory>
#include <iostream>
#include <optional>
#include <fstream>
#include <filesystem>
#include <limits>
#include <string>
#include <chrono>
#include <algorithm>

// Inclusion des fichiers
#include "Jeu.hpp"
#include "RegleConway.hpp"
#include "Grille.hpp"
#include "Cellule.hpp"

const int cellSize = 10;


// Lecture des dimensions du fichier
bool lireDimensions(const std::string& nomFichier, int& lignes, int& colonnes) {

    std::ifstream fichier(nomFichier);

    if (!fichier.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir le fichier." << std::endl;
        return false;
    }

    fichier >> lignes >> colonnes;

    if (!fichier || lignes <= 0 || colonnes <= 0) {
        std::cerr << "Erreur : dimensions invalides." << std::endl;
        return false;
    }

    return true;
}


// Dessin de la grille
void renderGrid(sf::RenderWindow& window, const Jeu& jeu) {

    window.clear(sf::Color(25, 25, 30));

    sf::RectangleShape cell(
        sf::Vector2f(
            static_cast<float>(cellSize - 1),
            static_cast<float>(cellSize - 1)
        )
    );

    const Grille& grille = jeu.getGrille();

    for (int i = 0; i < grille.getM(); ++i) {

        for (int j = 0; j < grille.getN(); ++j) {

            if (grille.getCellule(i, j).estVivante()) {

                cell.setPosition({
                    static_cast<float>(j * cellSize),
                    static_cast<float>(i * cellSize)
                });

                cell.setFillColor(sf::Color(100, 220, 140));

            } else {

                cell.setFillColor(sf::Color(40, 40, 48));
            }

            cell.setPosition({
                static_cast<float>(j * cellSize),
                static_cast<float>(i * cellSize)
            });

            window.draw(cell);
        }
    }

    window.display();
}

void dessinerTexte(
    sf::RenderWindow& window,
    const sf::Font& font,
    const std::string& contenu,
    unsigned int taille,
    float x,
    float y,
    sf::Color couleur = sf::Color::White
) {
    sf::Text texte(font, contenu, taille);

    texte.setPosition({x, y});
    texte.setFillColor(couleur);

    window.draw(texte);
}


// Lancement du mode graphique
void lancerModeGraphique(
    const std::string& nomFichier,
    int t_max,
    int lignes,
    int colonnes

    const int cellSize = 10;
    const int largeurPanneau = 260;

    const unsigned int largeurFenetre =
    colonnes * cellSize + largeurPanneau;

    const unsigned int hauteurFenetre =
    std::max(lignes * cellSize, 500);

    sf::RenderWindow window(
        sf::VideoMode({largeurFenetre, hauteurFenetre}),
        "Jeu de la Vie - Conway"
    );

    // Création de la règle de Conway
    auto regle = std::make_unique<RegleConway>();

    // Création du jeu
    Jeu jeu(lignes, colonnes, std::move(regle), t_max);

    // Chargement de la grille initiale
    jeu.chargerGrille(nomFichier);

    // Création de la fenêtre SFML
    sf::RenderWindow window(
        sf::VideoMode({
            static_cast<unsigned int>(colonnes * cellSize),
            static_cast<unsigned int>(lignes * cellSize)
        }),
        "Jeu de la Vie - Mode Graphique"
    );

    // Limitation du nombre d'images par seconde
    window.setVerticalSyncEnabled(false);
    window.setFramerateLimit(60);

    sf::Font font;

    if (!font.openFromFile("fonts/arial.ttf")) {
        std::cerr << "Erreur : impossible de charger la police."
                  << std::endl;
        return;
    }

    // La simulation démarre automatiquement
    bool enPause = false;

    // Intervalle entre deux générations (en millisecondes)
    int intervalleMs = 100;

    // Horloge permettant de contrôler la vitesse
    sf::Clock horloge;

    // Boucle principale
    while (window.isOpen()) {

        float panneauX = colonnes * cellSize;

        // Fond du panneau
        sf::RectangleShape panneau(
            sf::Vector2f(
                static_cast<float>(largeurPanneau),
                static_cast<float>(hauteurFenetre)
            )
        );

        panneau.setPosition({panneauX, 0});
        panneau.setFillColor(sf::Color(32, 35, 42));

        window.draw(panneau);

        // Titre
        dessinerTexte(window, font,"COMMANDES", 25, panneauX + 20, 25, sf::Color(100, 220, 140));

        // Séparateur
        sf::RectangleShape separateur(sf::Vector2f(220, 2));

        separateur.setPosition({panneauX + 20, 65});
        separateur.setFillColor(sf::Color(100, 220, 140));

        window.draw(separateur);

        // Raccourcis clavier
        dessinerTexte(window, font, "ESPACE", 16, panneauX + 20, 95, sf::Color(100, 220, 140));

        dessinerTexte(window, font, "Pause / Reprendre", 14, panneauX + 20, 120);

        dessinerTexte(window, font, "FLECHE DROITE", 16, panneauX + 20, 165, sf::Color(100, 220, 140));

        dessinerTexte(window, font, "Generation suivante", 14, panneauX + 20, 190);

        dessinerTexte(window, font, "FLECHE HAUT", 16, panneauX + 20, 235, sf::Color(100, 220, 140));

        dessinerTexte(window, font, "Accelerer", 14, panneauX + 20, 260);

        dessinerTexte(window, font, "FLECHE BAS", 16, panneauX + 20, 305, sf::Color(100, 220, 140));

        dessinerTexte(window, font, "Ralentir", 14, panneauX + 20, 330);

        dessinerTexte(window, font, "R", 16, panneauX + 20, 375, sf::Color(100, 220, 140));

        dessinerTexte(window, font, "Reinitialiser", 14, panneauX + 20, 400);

        dessinerTexte(window, font, "ECHAP", 16, panneauX + 20, 445, sf::Color(100, 220, 140));

        dessinerTexte(window, font, "Quitter", 14, panneauX + 20, 470);

        dessinerTexte(window, font, "ETAT", 18, panneauX + 20, 520, sf::Color(100, 220, 140));

        std::string etatSimulation;

        if (simulationTerminee) {
            etatSimulation = "Stable / Terminee";
        }
        else if (enPause) {
            etatSimulation = "En pause";
        }
        else {
            etatSimulation = "En cours";
        }

        dessinerTexte(window, font, etatSimulation, 15, panneauX + 20, 550);

        dessinerTexte(window,font,"Vitesse : " + std::to_string(intervalleMs) + " ms", 15, panneauX + 20, 590);

        // Gestion des événements
        while (const std::optional<sf::Event> event = window.pollEvent()) {

            // Fermeture de la fenêtre
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            // Gestion du clavier
            if (const auto* keyPressed =
                event->getIf<sf::Event::KeyPressed>()) {

                switch (keyPressed->code) {

                    // Pause / Reprise
                    case sf::Keyboard::Key::Space:

                        enPause = !enPause;

                        horloge.restart();

                        std::cout << (enPause
                            ? "Simulation en pause."
                            : "Simulation reprise.")
                            << std::endl;

                        break;

                    // Accélération
                    case sf::Keyboard::Key::Up:

                        intervalleMs = std::max(20, intervalleMs - 20);

                        std::cout << "Vitesse : "
                                  << intervalleMs << " ms"
                                  << std::endl;

                        break;

                    // Ralentissement
                    case sf::Keyboard::Key::Down:

                        intervalleMs = std::min(1000, intervalleMs + 20);

                        std::cout << "Vitesse : "
                                  << intervalleMs << " ms"
                                  << std::endl;

                        break;

                    // Fermeture avec Echap
                    case sf::Keyboard::Key::Escape:

                        window.close();

                        break;

                    default:
                        break;
                }
            }
        }

        // Exécution d'une génération
        if (!enPause && !jeu.estTermine()) {

            if (horloge.getElapsedTime().asMilliseconds() >= intervalleMs) {

                jeu.executerTour();

                horloge.restart();
            }
        }

        // Affichage de la grille
        renderGrid(window, jeu);
    }
}


// Lancement du mode console
void lancerModeConsole(const std::string& nomFichier,int t_max,int lignes,int colonnes) {

    auto regle = std::make_unique<RegleConway>();

    Jeu jeu(lignes, colonnes, std::move(regle), t_max);

    // Chargement de la grille initiale
    jeu.chargerGrille(nomFichier);

    // Récupération du nom du fichier sans extension
    std::filesystem::path cheminEntree(nomFichier);

    std::string nomSortie =
        cheminEntree.stem().string() + "_out";

    // Création du chemin du dossier de sortie
    std::filesystem::path dossierSortie =
        cheminEntree.parent_path() / nomSortie;

    // Exécution et sauvegarde des itérations
    jeu.executerModeConsole(dossierSortie.string());
}


// Programme principal
int main() {

    std::cout << "======================================" << std::endl;
    std::cout << "             JEU DE LA VIE" << std::endl;
    std::cout << "======================================" << std::endl;

    std::cout << "\nBienvenue dans le Jeu de la Vie !" << std::endl;

    std::string nomFichier;

    int lignes;
    int colonnes;
    int t_max;
    int choix;
    char changerFichier;

    // Boucle principale : permet de changer de fichier
    do {

        // Demande du fichier
        std::cout << "\nNom du fichier de configuration : ";

        std::getline(std::cin >> std::ws, nomFichier);

        // Lecture des dimensions
        if (!lireDimensions(nomFichier, lignes, colonnes)) {
            std::cout << "Impossible de charger ce fichier." << std::endl;
            continue;
        }

        std::cout << "\nDimensions de la grille : "
                  << lignes << " x " << colonnes << std::endl;


        // Demande du nombre d'itérations
        do {

            std::cout << "\nNombre maximal d'iterations : ";

            if (!(std::cin >> t_max)) {

                std::cout << "Erreur : veuillez saisir un nombre entier."<< std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
                t_max = 0;
            }

            if (t_max <= 0) {
                std::cout << "Erreur : le nombre d'iterations doit etre positif."
                          << std::endl;
            }

        } while (t_max <= 0);


        // Choix du mode
        do {

            std::cout << "\n========== CHOIX DU MODE =========="
                      << std::endl;

            std::cout << "1. Mode Console" << std::endl;
            std::cout << "2. Mode Graphique" << std::endl;
            std::cout << "0. Quitter le jeu" << std::endl;

            std::cout << "===================================" << std::endl;

            std::cout << "Votre choix : ";

            if (!(std::cin >> choix)) {

                std::cout << "Erreur : veuillez saisir un nombre."<< std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');

                choix = -1;
                continue;
            }

            switch (choix) {

                case 1:

                    std::cout << "\nLancement du mode Console..."<< std::endl;
                    lancerModeConsole(nomFichier, t_max, lignes, colonnes);
                    break;


                case 2:

                    std::cout << "\nLancement du mode Graphique..."<< std::endl;
                    lancerModeGraphique(nomFichier, t_max, lignes, colonnes);
                    break;


                case 0:

                    std::cout << "\nFermeture du Jeu de la Vie. Au revoir !"<< std::endl;
                    return 0;


                default:

                    std::cout << "\nChoix invalide. Veuillez recommencer." << std::endl;
                    break;
            }

        } while (choix != 1 && choix != 2);


        //  Demande si l'utilisateur souhaite changer de fichier
        std::cout << "\nSouhaitez-vous changer de fichier ? (o/n) : ";

        std::cin >> changerFichier;

        while (changerFichier != 'o' &&
               changerFichier != 'O' &&
               changerFichier != 'n' &&
               changerFichier != 'N') {

            std::cout << "Reponse invalide. Saisissez o ou n : ";
            std::cin >> changerFichier;
        }

    } while (changerFichier == 'o' || changerFichier == 'O');


    std::cout << "\nFermeture du Jeu de la Vie. Au revoir !"
              << std::endl;

    return 0;
}