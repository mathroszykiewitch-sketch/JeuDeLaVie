---
config:
  theme: redux-color
---

sequenceDiagram

    actor Utilisateur

    participant Main
    participant Interface
    participant Jeu
    participant Grille
    participant Cellule
    participant Etat
    participant RegleConway

    Utilisateur->>Main: Lancer le programme

    Main->>Jeu: Construire Jeu(m,n,regle,t_max)

    Main->>Interface: Construire interface

    Interface->>Jeu: lancer()

    loop Tant que le jeu n'est pas terminé

        Interface->>Jeu: estTermine()

        Jeu-->>Interface: false

        Interface->>Jeu: executerTour()

        Jeu->>Grille: preparerTour(regle)

        Grille->>Grille: Copier les états dans tamponMatrice

        loop Pour chaque cellule

            Grille->>Cellule: verifierEtat()

            Cellule->>Etat: verifier()

            Etat->>Grille: compterVoisinsVivants()

            Grille-->>Etat: Nombre de voisins

            Etat->>RegleConway: doitVivre(etat, voisins)

            RegleConway-->>Etat: Nouvel état

            Etat->>Cellule: setEtat()

        end

        Grille-->>Jeu: changement détecté

        Jeu->>Grille: appliquerMiseAJour()

        Jeu->>Jeu: Incrémenter compteur

        Jeu->>Jeu: Détecter stabilité

        Jeu-->>Interface: Fin du tour

        Interface->>Interface: Afficher la grille

    end

    Interface-->>Utilisateur: Afficher résultat final