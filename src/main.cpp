
#include <SFML/Graphics.hpp>
#include <memory>
#include <iostream>
#include <optional>
#include <fstream>
#include <filesystem>
#include <limits>
#include <string>
#include <algorithm>

#include "Jeu.hpp"
#include "RegleConway.hpp"
#include "Grille.hpp"
#include "Cellule.hpp"

constexpr int cellSize = 15;
constexpr int largeurPanneau = 260;

// =====================================================
// LECTURE DES DIMENSIONS
// =====================================================

bool lireDimensions(const std::string& nomFichier, int& lignes, int& colonnes) {
    std::ifstream fichier(nomFichier);

    if (!fichier.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir le fichier."<< std::endl;
        return false;
    }

    fichier >> lignes >> colonnes;

    if (!fichier || lignes <= 0 || colonnes <= 0) {
        std::cerr << "Erreur : dimensions invalides."<< std::endl;
        return false;
    }

    return true;
}

// =====================================================
// AFFICHAGE DU TEXTE
// =====================================================

void dessinerTexte(sf::RenderWindow& window, const sf::Font& font, const std::string& contenu, unsigned int taille, float x, float y, sf::Color couleur = sf::Color::White) {
    sf::Text texte(font, contenu, taille);

    texte.setPosition({x, y});
    texte.setFillColor(couleur);

    window.draw(texte);
}

// =====================================================
// AFFICHAGE DE LA GRILLE
// =====================================================

void renderGrid(
    sf::RenderWindow& window,
    const Jeu& jeu
) {
    const Grille& grille = jeu.getGrille();

    sf::RectangleShape cellule(
        sf::Vector2f(
            static_cast<float>(cellSize - 1),
            static_cast<float>(cellSize - 1)
        )
    );

    for (int i = 0; i < grille.getM(); ++i) {

        for (int j = 0; j < grille.getN(); ++j) {

            cellule.setPosition({
                static_cast<float>(j * cellSize),
                static_cast<float>(i * cellSize)
            });

            if (grille.getCellule(i, j).estVivante()) {
                cellule.setFillColor(
                    sf::Color(100, 220, 140)
                );
            }
            else {
                cellule.setFillColor(
                    sf::Color(40, 40, 48)
                );
            }

            window.draw(cellule);
        }
    }
}

// =====================================================
// AFFICHAGE DU PANNEAU DE COMMANDES
// =====================================================

void renderPanneau(sf::RenderWindow& window, const sf::Font& font, float panneauX, unsigned int hauteurFenetre, bool enPause, bool simulationTerminee, int intervalleMs) {
    // Fond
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
    dessinerTexte(window, font, "COMMANDES", 25, panneauX + 20, 25, sf::Color(100, 220, 140));

    // Séparateur
    sf::RectangleShape separateur(
        sf::Vector2f(220, 2)
    );

    separateur.setPosition({panneauX + 20, 65});
    separateur.setFillColor(sf::Color(100, 220, 140));

    window.draw(separateur);

    // Commandes
    dessinerTexte(window, font, "ESPACE", 16,
        panneauX + 20, 95, sf::Color(100, 220, 140));

    dessinerTexte(window, font, "Pause / Reprendre", 14,
        panneauX + 20, 120);

    dessinerTexte(window, font, "FLECHE DROITE", 16,
        panneauX + 20, 165, sf::Color(100, 220, 140));

    dessinerTexte(window, font, "Generation suivante", 14,
        panneauX + 20, 190);

    dessinerTexte(window, font, "FLECHE HAUT", 16,
        panneauX + 20, 235, sf::Color(100, 220, 140));

    dessinerTexte(window, font, "Accelerer", 14,
        panneauX + 20, 260);

    dessinerTexte(window, font, "FLECHE BAS", 16,
        panneauX + 20, 305, sf::Color(100, 220, 140));

    dessinerTexte(window, font, "Ralentir", 14,
        panneauX + 20, 330);

    dessinerTexte(window, font, "R", 16,
        panneauX + 20, 375, sf::Color(100, 220, 140));

    dessinerTexte(window, font, "Reinitialiser", 14,
        panneauX + 20, 400);

    dessinerTexte(window, font, "ECHAP", 16,
        panneauX + 20, 445, sf::Color(100, 220, 140));

    dessinerTexte(window, font, "Quitter", 14,
        panneauX + 20, 470);

    // État de la simulation
    dessinerTexte(
        window,
        font,
        "ETAT",
        18,
        panneauX + 20,
        520,
        sf::Color(100, 220, 140)
    );

    std::string etat;

    if (simulationTerminee) {
        etat = "Terminee";
    }
    else if (enPause) {
        etat = "En pause";
    }
    else {
        etat = "En cours";
    }

    dessinerTexte(
        window,
        font,
        etat,
        15,
        panneauX + 20,
        550
    );

    // Vitesse
    dessinerTexte(
        window,
        font,
        "Intervalle : " + std::to_string(intervalleMs) + " ms",
        14,
        panneauX + 20,
        590
    );
}

// =====================================================
// MODE GRAPHIQUE
// =====================================================

void lancerModeGraphique(
    const std::string& nomFichier,
    int t_max,
    int lignes,
    int colonnes
) {
    // Dimensions de la fenêtre
    const unsigned int largeurGrille =
        static_cast<unsigned int>(colonnes * cellSize);

    const unsigned int hauteurGrille =
        static_cast<unsigned int>(lignes * cellSize);

    const unsigned int largeurFenetre =
        largeurGrille + largeurPanneau;

    const unsigned int hauteurFenetre =
        std::max(hauteurGrille, 620u);

    // Création de la fenêtre
    sf::RenderWindow window(
        sf::VideoMode({
            largeurFenetre,
            hauteurFenetre
        }),
        "Jeu de la Vie - Conway"
    );

    window.setFramerateLimit(60);
    window.setVerticalSyncEnabled(false);

    // Chargement de la police
    sf::Font font;

    if (!font.openFromFile("fonts/arial.ttf")) {
        std::cerr << "Erreur : impossible de charger la police."
                  << std::endl;
        return;
    }

    // Création du jeu
    auto creerJeu = [&]() {
        auto nouveauJeu = std::make_unique<Jeu>(
            lignes,
            colonnes,
            std::make_unique<RegleConway>(),
            t_max
        );

        nouveauJeu->chargerGrille(nomFichier);

        return nouveauJeu;
    };

    std::unique_ptr<Jeu> jeu = creerJeu();

    // Paramètres de simulation
    bool enPause = false;
    bool simulationTerminee = jeu->estTermine();

    int intervalleMs = 100;

    sf::Clock horloge;

    const float panneauX =
        static_cast<float>(largeurGrille);

    // =================================================
    // BOUCLE PRINCIPALE
    // =================================================

    while (window.isOpen()) {

        // ---------------------------------------------
        // GESTION DES ÉVÉNEMENTS
        // ---------------------------------------------

        while (const std::optional<sf::Event> event =
            window.pollEvent()) {

            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* touche =
                event->getIf<sf::Event::KeyPressed>()) {

                switch (touche->code) {

                    // PAUSE / REPRISE
                    case sf::Keyboard::Key::Space:

                        if (!simulationTerminee) {
                            enPause = !enPause;
                            horloge.restart();
                        }

                        break;

                    // GÉNÉRATION SUIVANTE
                    case sf::Keyboard::Key::Right:

                        if (enPause && !simulationTerminee) {

                            jeu->executerTour();

                            simulationTerminee =
                                jeu->estTermine();
                        }

                        break;

                    // ACCÉLÉRER
                    case sf::Keyboard::Key::Up:

                        intervalleMs =
                            std::max(20, intervalleMs - 20);

                        break;

                    // RALENTIR
                    case sf::Keyboard::Key::Down:

                        intervalleMs =
                            std::min(1000, intervalleMs + 20);

                        break;

                    // RÉINITIALISER
                    case sf::Keyboard::Key::R:

                        jeu = creerJeu();

                        simulationTerminee =
                            jeu->estTermine();

                        enPause = false;

                        horloge.restart();

                        break;

                    // QUITTER
                    case sf::Keyboard::Key::Escape:

                        window.close();

                        break;

                    default:
                        break;
                }
            }
        }

        // ---------------------------------------------
        // EXÉCUTION DE LA SIMULATION
        // ---------------------------------------------

        if (!enPause && !simulationTerminee) {

            if (horloge.getElapsedTime().asMilliseconds()
                >= intervalleMs) {

                jeu->executerTour();

                simulationTerminee =
                    jeu->estTermine();

                if (simulationTerminee) {
                    enPause = true;

                    std::cout
                        << "Simulation terminee."
                        << std::endl;
                }

                horloge.restart();
            }
        }

        // ---------------------------------------------
        // AFFICHAGE
        // ---------------------------------------------

        window.clear(sf::Color(25, 25, 30));

        // Grille
        renderGrid(window, *jeu);

        // Panneau de commandes
        renderPanneau(
            window,
            font,
            panneauX,
            hauteurFenetre,
            enPause,
            simulationTerminee,
            intervalleMs
        );

        window.display();
    }
}

// =====================================================
// MODE CONSOLE
// =====================================================

void lancerModeConsole(
    const std::string& nomFichier,
    int t_max,
    int lignes,
    int colonnes
) {
    auto regle = std::make_unique<RegleConway>();

    Jeu jeu(
        lignes,
        colonnes,
        std::move(regle),
        t_max
    );

    jeu.chargerGrille(nomFichier);

    std::filesystem::path cheminEntree(nomFichier);

    std::string nomSortie =
        cheminEntree.stem().string() + "_out";

    std::filesystem::path dossierSortie =
        cheminEntree.parent_path() / nomSortie;

    jeu.executerModeConsole(dossierSortie.string());
}

// =====================================================
// PROGRAMME PRINCIPAL
// =====================================================

int main() {

    std::cout
        << "======================================"
        << std::endl;

    std::cout
        << "             JEU DE LA VIE"
        << std::endl;

    std::cout
        << "======================================"
        << std::endl;

    std::string nomFichier;

    int lignes = 0;
    int colonnes = 0;
    int t_max = 0;
    int choix = -1;

    char changerFichier = 'o';

    do {

        // ---------------------------------------------
        // FICHIER D'ENTRÉE
        // ---------------------------------------------

        std::cout
            << "\nNom du fichier de configuration : ";

        std::getline(std::cin >> std::ws, nomFichier);

        if (!lireDimensions(nomFichier, lignes, colonnes)) {
            continue;
        }

        std::cout
            << "\nDimensions de la grille : "
            << lignes << " x " << colonnes
            << std::endl;

        // ---------------------------------------------
        // NOMBRE MAXIMAL D'ITÉRATIONS
        // ---------------------------------------------

        do {

            std::cout
                << "\nNombre maximal d'iterations : ";

            if (!(std::cin >> t_max)) {

                std::cout
                    << "Erreur : veuillez saisir un entier."
                    << std::endl;

                std::cin.clear();

                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(),
                    '\n'
                );

                t_max = 0;
            }

            if (t_max <= 0) {
                std::cout
                    << "Le nombre d'iterations doit etre positif."
                    << std::endl;
            }

        } while (t_max <= 0);

        // ---------------------------------------------
        // CHOIX DU MODE
        // ---------------------------------------------

        do {

            std::cout
                << "\n========== CHOIX DU MODE =========="
                << std::endl;

            std::cout << "1. Mode Console" << std::endl;
            std::cout << "2. Mode Graphique" << std::endl;
            std::cout << "0. Quitter le jeu" << std::endl;

            std::cout
                << "==================================="
                << std::endl;

            std::cout << "Votre choix : ";

            if (!(std::cin >> choix)) {

                std::cout
                    << "Erreur : veuillez saisir un nombre."
                    << std::endl;

                std::cin.clear();

                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(),
                    '\n'
                );

                choix = -1;
                continue;
            }

            switch (choix) {

                case 1:

                    std::cout
                        << "\nLancement du mode Console..."
                        << std::endl;

                    lancerModeConsole(
                        nomFichier,
                        t_max,
                        lignes,
                        colonnes
                    );

                    break;

                case 2:

                    std::cout
                        << "\nLancement du mode Graphique..."
                        << std::endl;

                    lancerModeGraphique(
                        nomFichier,
                        t_max,
                        lignes,
                        colonnes
                    );

                    break;

                case 0:

                    std::cout
                        << "\nFermeture du Jeu de la Vie."
                        << std::endl;

                    return 0;

                default:

                    std::cout
                        << "\nChoix invalide."
                        << std::endl;

                    break;
            }

        } while (choix != 1 && choix != 2 && choix != 0);

        if (choix == 0) {
            break;
        }

        // ---------------------------------------------
        // CHANGEMENT DE FICHIER
        // ---------------------------------------------

        std::cout
            << "\nSouhaitez-vous changer de fichier ? (o/n) : ";

        std::cin >> changerFichier;

        while (
            changerFichier != 'o' &&
            changerFichier != 'O' &&
            changerFichier != 'n' &&
            changerFichier != 'N'
        ) {
            std::cout
                << "Reponse invalide. Saisissez o ou n : ";

            std::cin >> changerFichier;
        }

    } while (
        changerFichier == 'o' ||
        changerFichier == 'O'
    );

    std::cout
        << "\nFermeture du Jeu de la Vie. Au revoir !"
        << std::endl;

    return 0;
}