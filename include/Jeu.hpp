#ifndef JEU_HPP
#define JEU_HPP

#include <string>
#include <memory>
#include "Grille.hpp"
#include "Regle.hpp"

class Jeu {
private:
    Grille grille;
    std::unique_ptr<Regle> regle;
    int t;       // Itération courante
    int t_max;   // Nombre max d'itérations

public:
    Jeu(int m, int n, std::unique_ptr<Regle> regleInitiale, int maxIter);

    void chargerGrille(const std::string& cheminFichier);
    void executerTour();
    bool estTermine() const;
    const Grille& getGrille() const;

    void executerModeConsole(const std::string& dossierSortie);
    void executerModeGraphique(); // Liaison SFML
};

#endif // JEU_HPP