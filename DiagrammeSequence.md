---
config:
  theme: redux-color
---
sequenceDiagram
    autonumber
    actor Utilisateur
    participant Main as main.cpp
    participant Jeu as Jeu.cpp
    participant Grille as Grille.cpp
    participant Regle as Regle
    participant Console as Système de Fichiers (_out)
    participant SFML as Fenêtre SFML

    %% Initialisation et Lecture du fichier
    Utilisateur->>Main: Lancer le programme 
    Utilisateur->>Main : Entrer le fichier
    Main->>Jeu: Entrer les dimensions de la matrice
    Jeu->>Grille: Initialiser les cellules
    Main->>Jeu: Charger la grille
    Jeu->>Grille: Initialiser les états (Vivant / Mort)

    %% Choix du mode d'exécution
    Main->>Jeu: Sélectionner le mode du jeu

    alt Mode Console (Batch - Fichier)
        Main->>Jeu: Lancer la boucle de simulation (n itérations)
        loop Pour chaque itération
            Jeu->>Grille: Compter les 8 voisins de chaque cellule
            Grille->>Regle: Appliquer la règle
            Regle-->>Grille: Renvoyer le nouvel état
            Grille->>Jeu: Mettre à jour la grille
            Jeu->>Console: Sauvegarder et écrire la grille dans <nom_fichier>_out
        end
        Console-->>Utilisateur: Génération des fichiers de sortie terminée

    else Mode Graphique (SFML - Temps Réel)
        Main->>SFML: Ouvrir la fenêtre de rendu
        loop Boucle principale SFML (Tant que la fenêtre est ouverte)
            SFML->>Main: Gestion du temps
            
            alt Simulation en pause ou arrêtée
                SFML-->>SFML: Attendre
            else Simulation active (Délai écoulé)
                Jeu->>Grille: Compter les 8 voisins de chaque cellule
                Grille->>Regle: Appliquer la règle
                Regle-->>Grille: Renvoyer le nouvel état 
                Grille->>Jeu: Mettre à jour la grille
                Jeu->>SFML: Transmettre la matrice
                SFML->>SFML: Dessiner la matrice
            end
        end
        SFML-->>Utilisateur: Fermeture propre de l'application
    end