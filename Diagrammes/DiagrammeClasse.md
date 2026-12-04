---
config:
  theme: redux-color
---

classDiagram

    class Jeu {
        -Grille grille
        -unique_ptr~Regle~ regle
        -int t
        -int t_max
        -bool stable
        +Jeu(int, int, unique_ptr~Regle~, int)
        +executerTour()
        +estTermine() bool
        +estStable() bool
        +getGrille() Grille&
        +getIteration() int
    }

    class Grille {
        -int m
        -int n
        -vector~vector~Cellule~~ matrice
        -vector~vector~Cellule~~ tamponMatrice
        +Grille(int, int)
        +getM() int
        +getN() int
        +getCellule(int, int) Cellule&
        +compterVoisinsVivants(int, int) int
        +preparerTour(Regle&) bool
        +appliquerMiseAJour()
    }

    class Cellule {
        -int i
        -int j
        -unique_ptr~Etat~ etat
        +Cellule(int, int, unique_ptr~Etat~)
        +getI() int
        +getJ() int
        +setEtat(unique_ptr~Etat~)
        +getEtat() Etat*
        +estVivante() bool
        +verifierEtat(Grille, int, int, Regle)
    }

    class Etat {
        <<abstract>>
        +estVivant() bool*
        +verifier(Cellule, Grille, int, int, Regle)*
    }

    class Vivant {
        +estVivant() bool
        +verifier(Cellule, Grille, int, int, Regle)
    }

    class Mort {
        +estVivant() bool
        +verifier(Cellule, Grille, int, int, Regle)
    }

    class Regle {
        <<abstract>>
        +doitVivre(bool, int) bool*
    }

    class RegleConway {
        +doitVivre(bool, int) bool
    }

    class GestionFichier {
        <<utility>>
        +chargerGrille(Grille, string) bool$
        +sauvegarderGrille(Grille, string) bool$
        +creerDossier(path) bool$
    }

    class Interface {
        <<abstract>>
        +lancer()*
    }

    class InterfaceConsole {
        -Jeu& jeu
        -path dossierSortie
        +lancer()
    }

    class InterfaceGraphique {
        -Jeu& jeu
        +lancer()
    }

    Jeu *-- Grille : possède
    Jeu *-- Regle : possède
    Grille *-- Cellule : contient
    Cellule *-- Etat : possède

    Etat <|-- Vivant
    Etat <|-- Mort

    Regle <|-- RegleConway

    Interface <|-- InterfaceConsole
    Interface <|-- InterfaceGraphique

    InterfaceConsole --> Jeu : utilise
    InterfaceGraphique --> Jeu : utilise

    GestionFichier ..> Grille : charge et sauvegarde
    Cellule ..> Regle : utilise
    Cellule ..> Grille : consulte
    Jeu ..> RegleConway : configuration possible