---
config:
  theme: redux-color
---

classDiagram
    direction TB

    class Main {
        +int main(int argc, char* argv[])
    }

    class Jeu {
        - Grille grille
        - std::unique_ptr<Regle> regle
        - int t
        - int t_max
        + Jeu(int m, int n)
        + void chargerGrille(const std::string& cheminFichier)
        + void executerTour()
        + bool estTermine() const
        + const Grille& getGrille() const
        + void executerModeConsole(const std::string& nomFichier)
        + void executerModeGraphique()
    }

    class Grille {
        - int m
        - int n
        - std::vector<std::vector<Cellule>> matrice
        - std::vector<std::vector<Cellule>> tamponMatrice
        + Grille(int m, int n)
        + int getm() const
        + int getn() const
        + Cellule& getCellule(int i, int j)
        + int compterVoisinsVivants(int i, int j) const 
        + void preparerTour()
        + void appliquerMiseAJour()
        + void sauvegarder(const std::string& chemin) const
    }

    class Cellule {
        - int i
        - int j
        - std::unique_ptr<Etat> etat
        + Cellule(int pi, int pj, Etat* initialEtat)
        + void setEtat(Etat* nouvelEtat)
        + Etat* getEtat() const
        + bool estVivante() const
        + void verifierEtat(const Grille& grille, int i, int j, Regle& regle)
    }

    class Etat {
        <<interface>>
        + virtual ~Etat() = default;
        + virtual void verifier(Cellule& cellule, const Grille& grille, int i, int j, Regle& regle) = 0
        + virtual bool estVivant() const = 0
    }

    class Vivant {
        + void verifier(Cellule& cellule, const Grille& grille, int i, int j, Regle& regle) override
        + bool estVivant() const override
    }

    class Mort {
        + void verifier(Cellule& cellule, const Grille& grille, int i, int j, Regle& regle) override
        + bool estVivant() const override
    }

    class Regle {
        <<interface>>
        + virtual ~Regle() = default;
        + virtual bool doitVivre(bool estActuellementVivant, int nbVoisins) const = 0
    }

    class RegleConway {
        + bool doitVivre(bool estActuellementVivant, int nbVoisins) const override
    }

    %% Relations
    Main --> Jeu 
    Jeu *-- Grille : Compose
    Jeu o-- Regle : Utilise
    Grille *-- Cellule : Compose
    Cellule *-- Etat : Possède
    
    Vivant --|> Etat : Hérite
    Mort --|> Etat : Hérite
    
    RegleConway --|> Regle : Hérite