---
config:
  theme: redux-color
---
sequenceDiagram
    autonumber
    actor Utilisateur
    participant Main as main.cpp
    participant Interface as InterfaceConsole ou InterfaceGraphique
    participant Jeu
    participant Grille
    participant Cellule
    participant Etat as Etat (Vivant / Mort)
    participant Regle as RegleConway
    participant Fichier as GestionFichier
    participant SFML as Fenetre SFML

    rect rgb(235, 245, 255)
        Note over Utilisateur,Fichier: Initialisation commune aux Consoles

        Utilisateur->>Main: Lancer le programme
        Main->>Utilisateur: Demander le chemin du fichier
        Utilisateur->>Main: Fournir le chemin

        Main->>Main: Lire les dimensions

        alt Fichier absent ou dimensions invalides
            Main-->>Utilisateur: Afficher une erreur et redemander un fichier
        else Fichier valide
            Main->>Utilisateur: Demander le nombre maximal d'iterations
            Utilisateur->>Main: Saisir t_max
            Main->>Utilisateur: Proposer Console ou Graphique
            Utilisateur->>Main: Choisir le mode

            Main->>Jeu: Initialiser le jeu
            Jeu->>Grille: Construire la grille et ses cellules

            Main->>Fichier: Charger la grille
            Fichier->>Fichier: Lire dimensions et valeurs 0/1

            alt Donnees invalides ou dimensions incompatibles
                Fichier-->>Main: false
                Main-->>Utilisateur: Chargement impossible
            else Chargement valide
                Fichier->>Grille: Affecter les etats Vivant / Mort
                Fichier-->>Main: true
            end
        end
    end

    alt Mode console
        Main->>Interface: Construire Interface Console
        Main->>Interface: Lancer la Simulation

        Interface->>Fichier: Créer le dossier de sauvegarde
        Interface->>Fichier: Sauvegarder

        loop Tant que Jeu.estTermine() == false
            Interface->>Jeu: Executer un tour
            Jeu->>Grille: Préparation du tour
            Grille->>Grille: Copier les etats dans la matrice tampon

            loop Pour chaque cellule
                Grille->>Cellule: Vérifier état de la cellule
                Cellule->>Etat: Vérifier
                Etat->>Grille: Compter les voisins vivants
                Grille-->>Etat: Nombre de voisins
                Etat->>Regle: Appliquer la règle
                Regle-->>Etat: Changer le nouvel etat

                opt L'etat doit changer
                    Etat->>Cellule: Mettre à jour l'état
                end
            end

            Grille-->>Jeu: Changement détecté 
            Jeu->>Grille: Appliquer la mise à jour
            Jeu->>Jeu: Incrementer t et mettre a jour stable
            Jeu-->>Interface: Fin du tour
            Interface->>Fichier: Sauvegarder la grille
        end

        Interface-->>Utilisateur: Indiquer stabilite ou limite atteinte et dossier de sortie

    else Mode graphique
        Main->>Interface: Construire Interface Graphique
        Main->>Interface: Lancer

        Interface->>SFML: Creer fenetre, charger police et demarrer horloge

        loop Tant que la fenetre SFML est ouverte
            SFML-->>Interface: Evenements clavier et temps ecoule

            alt Echap ou fermeture de fenetre
                Interface->>SFML: Fermer la fenetre
            else Espace
                Interface->>Interface: Basculer pause / reprise
            else Fleche droite et simulation en pause
                Interface->>Jeu: Executer un tour
            else Fleche haut ou bas
                Interface->>Interface: Modifier intervalle de simulation
            else Simulation active et delai ecoule
                Interface->>Jeu:  Executer un tour
            else Simulation en pause ou delai non ecoule
                Interface->>Interface: Ne pas faire evoluer le jeu
            end

            opt Un tour a ete execute
                Jeu->>Grille: Préparation du tour
                Grille->>Grille: Copier les etats dans la matrice tampon

                loop Pour chaque cellule
                    Grille->>Cellule: Vérifier etat
                    Cellule->>Etat: Verifier
                    Etat->>Grille: Compter les voisins vivants
                    Grille-->>Etat: Nombre de voisins
                    Etat->>Regle: Appliquer les règles
                    Regle-->>Etat: Nouvel etat

                    opt L'etat doit changer
                        Etat->>Cellule: Mise à jour de l'état
                    end
                end

                Grille-->>Jeu: Indiquer si la grille a change
                Jeu->>Grille: Appliquer la mise à jour
                Jeu->>Jeu: Incrementer t et detecter la stabilite
                Jeu-->>Interface: Etat du jeu actualiser
            end

            Interface->>SFML: Dessiner grille, panneau et commandes
            SFML-->>Utilisateur: Afficher la simulation
        end

        Interface-->>Utilisateur: Fermer proprement l'interface
    end