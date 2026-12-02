---
config:
  theme: redux-color
---
stateDiagram-v2
    [*] --> Initialisation 
    Initialisation : Démarrer le jeu

    Initialisation --> Detection 
    Detection : Choisir le fichier
    Detection --> LectureEntree : Oui
    LectureEntree : Lire le fichier
    Detection --> Detection : Non

    LectureEntree --> ExtractionDimensions
    ExtractionDimensions : Récuperer les dimensions de la matrice

    ExtractionDimensions --> ChargementMatrice
    ChargementMatrice : Charger la matrice

    ChargementMatrice --> SelectionMode

    SelectionMode : Selectionner le mode
    SelectionMode --> ModeConsole : Mode batch / Fichiers
    SelectionMode --> ModeGraphique : Mode interactif SFML

    state ModeConsole {
        state JeuC {
            JeuC : Jeu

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

        VerificationIteration --> JeuC : Non
        VerificationIteration --> [*] : Oui
    }

    state ModeGraphique {
        [*] --> GestionTemps
        GestionTemps : Temps en pause ?

        GestionTemps --> GestionTemps : Oui
        GestionTemps --> JeuG : Non

        state JeuG {
            JeuG : Jeu

            [*] --> ComptageG
            ComptageG : Vérifier l'état des cellules voisines

            ComptageG --> RegleG
            RegleG : Appliquer la règle de Conway

            RegleG --> MajG
            MajG : Mettre à jour l'état dans la matrice
        }

        JeuG --> Simulation 
        Simulation : Dessiner la matrice

        Simulation --> GestionTemps
    }

    ModeConsole --> Fin
    ModeGraphique --> Fin
    Fin : Fermer le jeu

    Fin --> [*]