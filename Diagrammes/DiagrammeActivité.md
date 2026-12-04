---
config:
  theme: redux-color
---

classDiagram
    direction TB

    class Jeu {
        -Grille grille
        -unique_ptr~Regle~ regle
        -int t
        -int t_max
        -bool stable
        +Jeu(int m, int n, unique_ptr~Regle~ regleInitiale, int t_max)
        +executerTour() void
        +estTermine() bool
        +estStable() bool
        +getGrille() Grille&
        +getGrille() const Grille&
        +getIteration() int
    }

    class Grille {
        -int m
        -int n
        -vector~vector~Cellule~~ matrice
        -vector~vector~Cellule~~ tamponMatrice
        +Grille(int m, int n)
        +getM() int
        +getN() int
        +getCellule(int i, int j) Cellule&
        +getCellule(int i, int j) const Cellule&
        +compterVoisinsVivants(int i, int j) int
        +preparerTour(Regle& regle) bool
        +appliquerMiseAJour() void
    }

    class Cellule {
        -int i
        -int j
        -unique_ptr~Etat~ etat
        +Cellule(int i, int j, unique_ptr~Etat~ initialEtat)
        +~Cellule()
        +Cellule(Cellule&&)
        +operator=(Cellule&&) Cellule&
        +Cellule(const Cellule&) delete
        +operator=(const Cellule&) delete
        +getI() int
        +getJ() int
        +setEtat(unique_ptr~Etat~ nouvelEtat) void
        +getEtat() Etat*
        +estVivante() bool
        +verifierEtat(const Grille& grille, int i, int j, Regle& regle) void
    }

    class Etat {
        <<abstract>>
        +~Etat()
        +estVivant() bool*
        +verifier(Cellule& cellule, const Grille& grille, int i, int j, Regle& regle) void*
    }

    class Vivant {
        +estVivant() bool
        +verifier(Cellule& cellule, const Grille& grille, int i, int j, Regle& regle) void
    }

    class Mort {
        +estVivant() bool
        +verifier(Cellule& cellule, const Grille& grille, int i, int j, Regle& regle) void
    }

    class Regle {
        <<abstract>>
        +~Regle()
        +doitVivre(bool estActuellementVivante, int nbVoisins) bool*
    }

    class RegleConway {
        +doitVivre(bool estActuellementVivante, int nbVoisins) bool
    }

    class GestionFichier {
        <<utility>>
        +chargerGrille(Grille& grille, string chemin) bool$
        +sauvegarderGrille(const Grille& grille, string chemin) bool$
        +creerDossier(path chemin) bool$
    }

    class Interface {
        <<abstract>>
        +~Interface()
        +lancer() void*
    }

    class InterfaceConsole {
        -Jeu& jeu
        -filesystem::path dossierSortie
        +InterfaceConsole(Jeu& jeu, string dossierSortie)
        +lancer() void
    }

    class InterfaceGraphique {
        -Jeu& jeu
        -string cheminPolice
        -unsigned int tailleCellule
        -dessinerTexte(RenderWindow& fenetre, Font& police, string contenu, unsigned int taille, float x, float y, Color couleur) void
        -dessinerGrille(RenderWindow& fenetre) void
        -dessinerPanneau(RenderWindow& fenetre, Font& police, float positionX, unsigned int hauteur, bool enPause, bool terminee, int intervalleMs) void
        +InterfaceGraphique(Jeu& jeu, string cheminPolice, unsigned int tailleCellule)
        +lancer() void
    }

    Jeu "1" *-- "1" Grille : possède
    Jeu "1" *-- "1" Regle : possède
    Grille "1" *-- "0..*" Cellule : contient
    Cellule "1" *-- "1" Etat : possède

    Etat <|-- Vivant
    Etat <|-- Mort
    Regle <|-- RegleConway

    Interface <|-- InterfaceConsole
    Interface <|-- InterfaceGraphique

    InterfaceConsole --> Jeu : utilise
    InterfaceGraphique --> Jeu : utilise

    GestionFichier ..> Grille : charge et sauvegarde
    Cellule ..> Regle : applique
    Cellule ..> Grille : consulte
