---
config:
  theme: redux-color
---

stateDiagram-v2
    [*]--> Initialisation
    Initialisation : Initialisation du programme

    Initialisation --> Detection
    Detection : Fichier entrer ?

    Detection --> Lire : Oui
    Detection --> Detection : Non
    Lire : Lecture des dimensions de la grille

    Lire --> Jeu
    Jeu : Création de l'objet jeu

    Jeu --> Chargement
    Chargement : Chargement du fichier

    Chargement --> Reussite
    Reussite : Chargement Réussi ? 

    Reussite --> ErreurD : Non
    ErreurD : Afficher une erreur
    ErreurD --> Detection

    Reussite --> Iteration
    Iteration : Demander le nombre d'itération

    Iteration --> Choix 
    Choix : Choix du Mode

    Choix --> Console
    Choix --> Graphique

    state Console {
        state JeuC {
            [*] --> ComptageC
            ComptageC : Vérifier l'état des cellules voisines

            ComptageC --> RegleC
            RegleC : Appliquer la règle de Conway

            RegleC --> MajC
            MajC : Mettre à jour l'état dans la matrice
        }

        JeuC --> Sauvegarde
        Sauvegarde : Sauvegarder dans un dossier

        Sauvegarde --> VerificationIteration
        VerificationIteration : Nombre d'itération max atteint ? 

        VerificationIteration --> [*] : Oui
        VerificationIteration --> VerificationStable : Non
        VerificationStable : Matrice stable ?

        VerificationStable -->[*] : Oui
        VerificationStable --> AjoutC : Non
        AjoutC : Ajout d'une itération

        AjoutC --> JeuC
    }

    state Graphique {
        [*] --> GestionTemps
        GestionTemps : Temps en pause ?

        GestionTemps --> GestionTemps : Oui
        GestionTemps --> JeuG : Non

        state JeuG {

            [*] --> ComptageG
            ComptageG : Vérifier l'état des cellules voisines

            ComptageG --> RegleG
            RegleG : Appliquer la règle de Conway

            RegleG --> MajG
            MajG : Mettre à jour l'état dans la matrice
        }

        JeuG --> Simulation 
        Simulation : Dessiner la matrice

        Simulation --> Temps


        Simulation --> Temps
        Temps : Nombre d'itération max atteint ?

        Temps --> Stable : Non
        Temps --> [*] : Oui
        Stable : Matrice stable ?

        Stable --> AjoutG : Non
        Stable --> [*] : Oui
        AjoutG : Ajout d'une itération

        AjoutG --> GestionTemps
    }

    Console --> Demande
    Graphique --> Demande
    Demande : Choisir un autre fichier ?

    Demande --> Detection : Oui
    Demande --> Fin : Non
    Fin : Fermer le jeu

    Fin --> [*]