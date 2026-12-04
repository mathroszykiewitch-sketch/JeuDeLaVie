# Documentation technique du code — Jeu de la Vie

Ce document complète le README principal. Il décrit les fichiers C++ du dépôt, les bibliothèques et en-têtes inclus, ainsi que le rôle des fonctions définies dans les fichiers source et dans les tests.

Le projet implémente le Jeu de la Vie de Conway en C++17, avec une architecture orientée objet, deux modes d'exécution (console et graphique SFML), le chargement et la sauvegarde de grilles ainsi qu'un programme de tests.

---

# 1. Organisation du projet

```text
JeuDeLaVie/
├── include/                  # Déclarations des classes (.hpp)
├── src/                      # Implémentations (.cpp)
├── tests/
│   ├── Test.cpp              # Tests automatisés
│   ├── run_tests.sh          # Compilation et exécution des tests
│   └── TEST.md               # Documentation des tests
├── fonts/                    # Police utilisée par l'interface graphique
├── Grille1.txt               # Exemples de grilles d'entrée
├── Grille2.txt
├── Grille3.txt
├── Diagrammes/               # Diagrammes UML
└── README.md                 # Présentation et cahier des charges du projet
```

## Rôle des dossiers

- **include/** : contient les déclarations des classes, leurs attributs, leurs méthodes et les relations entre elles.
- **src/** : contient le code qui réalise concrètement les méthodes déclarées dans les fichiers d'en-tête.
- **tests/** : contient les vérifications automatiques du comportement du moteur et de la gestion des fichiers.
- **fonts/** : contient la police chargée par SFML. Le chemin par défaut attendu par l'interface est `fonts/arial.ttf`.
- **Diagrammes/** : regroupe les modèles UML du projet.

---

# 2. Bibliothèques et imports

Les directives `#include` rendent accessibles les déclarations des bibliothèques ou des autres classes utilisées par un fichier.

Les en-têtes de la bibliothèque standard C++ ne sont pas des bibliothèques externes à installer.

## 2.1 Bibliothèques standard C++

| Import | Rôle dans le projet |
|---|---|
| `<iostream>` | Entrées et sorties console : `std::cin`, `std::cout`, `std::cerr`. |
| `<fstream>` | Lecture et écriture de fichiers avec `std::ifstream` et `std::ofstream`. |
| `<string>` | Manipulation des chaînes de caractères et des chemins sous forme de texte. |
| `<limits>` | Accès à la valeur maximale de `std::streamsize`, utilisée pour vider une saisie incorrecte. |
| `<filesystem>` | Manipulation des chemins, création de dossiers, chemins temporaires et suppression de dossiers. |
| `<memory>` | Gestion de mémoire avec `std::unique_ptr` et création d'objets avec `std::make_unique`. |
| `<utility>` | Utilisation de `std::move` pour transférer la propriété d'un pointeur intelligent. |
| `<vector>` | Stockage dynamique des lignes, colonnes et données de grille. |
| `<stdexcept>` | Exceptions standard, notamment `std::invalid_argument` pour les paramètres invalides. |
| `<algorithm>` | Fonctions génériques comme `std::min` et `std::max`. |
| `<optional>` | Représentation d'un événement SFML qui peut être présent ou absent. |

## 2.2 Bibliothèque graphique SFML

| Import | Rôle |
|---|---|
| `<SFML/Graphics.hpp>` | Composants graphiques SFML : fenêtre, formes, texte, police, couleurs et dessin. |
| `<SFML/Window/Keyboard.hpp>` | Codes des touches du clavier utilisés par l'interface. |

SFML permet de créer une fenêtre graphique, d'afficher les cellules et de gérer les événements clavier.

## 2.3 Imports propres au projet

Les imports entre guillemets correspondent aux fichiers du projet.

| Import | Pourquoi il est utilisé |
|---|---|
| `Cellule.hpp` | Déclarer et manipuler les cellules de la grille. |
| `Etat.hpp` | Utiliser l'interface abstraite des états. |
| `Fichier.hpp` | Accéder aux fonctions de chargement, sauvegarde et création de dossier. |
| `Grille.hpp` | Accéder à la grille et à ses cellules. |
| `Interface.hpp` | Hériter de l'interface abstraite commune. |
| `InterfaceConsole.hpp` | Lancer le mode console. |
| `InterfaceGraphique.hpp` | Lancer le mode graphique SFML. |
| `Jeu.hpp` | Accéder au moteur de simulation. |
| `Mort.hpp` / `Vivant.hpp` | Créer ou reconnaître les deux états possibles d'une cellule. |
| `Regle.hpp` | Utiliser l'abstraction des règles. |
| `RegleConway.hpp` | Appliquer les règles classiques de Conway. |

Certains fichiers utilisent une déclaration anticipée comme `class Grille;` ou `class Jeu;`.

Elle indique au compilateur qu'une classe existe sans inclure immédiatement tout son fichier d'en-tête. Cela limite les dépendances et évite les inclusions circulaires.

---

# 3. Architecture orientée objet

Le moteur est séparé de l'affichage.

| Classe | Responsabilité |
|---|---|
| `Jeu` | Orchestre la simulation et contrôle son déroulement. |
| `Grille` | Stocke les cellules et calcule les générations. |
| `Cellule` | Possède un état et connaît sa position dans la grille. |
| `Etat` | Définit l'abstraction des états d'une cellule. |
| `Vivant` | Représente une cellule vivante. |
| `Mort` | Représente une cellule morte. |
| `Regle` | Définit l'abstraction des règles d'évolution. |
| `RegleConway` | Applique les règles de Conway. |
| `GestionFichier` | S'occupe des entrées et sorties de fichiers. |
| `Interface` | Définit un contrat commun aux interfaces. |
| `InterfaceConsole` | Propose une utilisation en console. |
| `InterfaceGraphique` | Propose une utilisation graphique avec SFML. |

## 3.1 Polymorphisme et mémoire

Les états sont manipulés à travers des pointeurs `std::unique_ptr<Etat>`.

La règle est également possédée par un `std::unique_ptr<Regle>`.

Cela permet de remplacer une implémentation concrète par une autre tout en conservant une interface commune.

`std::unique_ptr` exprime une propriété unique : l'objet est automatiquement détruit lorsque le pointeur propriétaire disparaît ou est remplacé.

La classe `Cellule` est donc déplaçable, mais non copiable.

## 3.2 Séparation des responsabilités

Le projet distingue trois grandes parties :

- **Logique métier** : calcul des générations, états des cellules et règles.
- **Gestion des fichiers** : chargement et sauvegarde des grilles.
- **Interfaces utilisateur** : affichage console ou graphique.

Cette organisation permet de faire évoluer l'affichage sans devoir réécrire les règles du jeu.

---

# 4. Fichiers d'en-tête — dossier `include/`

Les fichiers `.hpp` déclarent les classes et leurs méthodes. Les définitions exécutables se trouvent principalement dans `src/`.

## 4.1 `Cellule.hpp` — classe `Cellule`

Une cellule connaît sa position dans la grille et possède un état.

| Élément | Rôle |
|---|---|
| `Cellule(int i, int j, std::unique_ptr<Etat> initialEtat)` | Construit une cellule à la ligne `i`, colonne `j`, avec un état initial. |
| `~Cellule()` | Destructeur par défaut ; le pointeur intelligent libère automatiquement l'état. |
| `Cellule(Cellule&&)` | Autorise le déplacement d'une cellule, notamment lors de son stockage dans un vecteur. |
| `operator=(Cellule&&)` | Autorise l'affectation par déplacement. |
| Constructeur de copie supprimé | Empêche de copier une cellule qui possède un `unique_ptr`. |
| `getI() const` | Retourne la coordonnée de ligne. |
| `getJ() const` | Retourne la coordonnée de colonne. |
| `setEtat(...)` | Remplace l'état courant en transférant la propriété du nouvel état. |
| `getEtat() const` | Retourne un pointeur non propriétaire vers l'état courant. |
| `estVivante() const` | Indique si l'état courant est vivant. Retourne faux si le pointeur d'état est nul. |
| `verifierEtat(...)` | Délègue le calcul de l'état futur à l'objet d'état courant. |

## 4.2 `Etat.hpp` — classe abstraite `Etat`

Définit le comportement commun à tous les états d'une cellule.

| Méthode | Rôle |
|---|---|
| `~Etat()` | Destructeur virtuel pour garantir la destruction correcte des classes dérivées. |
| `estVivant() const` | Méthode virtuelle pure : chaque état indique s'il représente une cellule vivante. |
| `verifier(...)` | Méthode virtuelle pure : chaque état détermine comment la cellule doit évoluer en utilisant la grille et la règle. |

La classe est abstraite : elle ne peut pas être instanciée directement.

## 4.3 `Vivant.hpp` et `Mort.hpp`

Ces deux classes héritent de `Etat`.

| Classe | Méthode | Rôle |
|---|---|---|
| `Vivant` | `estVivant() const` | Retourne `true`. |
| `Vivant` | `verifier(...)` | Compte les voisins et vérifie si la cellule vivante survit. Si la règle indique qu'elle ne survit pas, son état devient `Mort`. |
| `Mort` | `estVivant() const` | Retourne `false`. |
| `Mort` | `verifier(...)` | Compte les voisins et vérifie si la cellule morte naît. Si la règle l'autorise, son état devient `Vivant`. |

## 4.4 `Regle.hpp` et `RegleConway.hpp`

| Classe | Méthode | Rôle |
|---|---|---|
| `Regle` | `~Regle()` | Destructeur virtuel. |
| `Regle` | `doitVivre(bool estActuellementVivante, int nbVoisins) const` | Méthode virtuelle pure qui décide si la cellule doit être vivante à la génération suivante. |
| `RegleConway` | `doitVivre(...)` | Implémente les règles de Conway : naissance avec 3 voisins ; survie avec 2 ou 3 voisins ; mort dans les autres cas. |

La séparation entre `Etat` et `Regle` permet de changer les règles du jeu sans réécrire les classes `Vivant` et `Mort`.

## 4.5 `Grille.hpp` — classe `Grille`

La grille contient deux matrices de cellules :

- `matrice` : génération actuellement affichée et utilisée pour compter les voisins.
- `tamponMatrice` : copie de travail dans laquelle sont calculés les états de la génération suivante.

| Méthode | Rôle |
|---|---|
| `Grille(int m, int n)` | Construit une grille de `m` lignes et `n` colonnes. Toutes les cellules sont initialisées mortes. Des dimensions non positives déclenchent une exception. |
| `getM() const` | Retourne le nombre de lignes. |
| `getN() const` | Retourne le nombre de colonnes. |
| `getCellule(i, j)` | Retourne une référence modifiable vers une cellule. La version constante retourne une référence constante. |
| `compterVoisinsVivants(i, j) const` | Compte les huit cellules voisines. Les coordonnées sont cycliques : les bords opposés sont reliés (grille torique). |
| `preparerTour(Regle&)` | Copie les états courants dans le tampon, calcule tous les états futurs à partir de la génération courante et retourne `true` si au moins une cellule change. |
| `appliquerMiseAJour()` | Recopie les états calculés dans le tampon vers la matrice principale. |

### Pourquoi deux matrices ?

Toutes les cellules d'une génération doivent être calculées à partir du même état précédent.

Si la matrice principale était modifiée au fur et à mesure du parcours, certaines cellules utiliseraient déjà des états de la nouvelle génération.

Le tampon évite ce problème.

## 4.6 `Jeu.hpp` — classe `Jeu`

Cette classe orchestre l'évolution de la grille.

| Méthode | Rôle |
|---|---|
| `Jeu(m, n, regleInitiale, t_max)` | Construit la grille, prend possession de la règle et initialise le compteur à zéro. Refuse une règle nulle ou une limite d'itérations non positive. |
| `executerTour()` | Exécute une génération si le jeu n'est pas terminé : prépare le tampon, applique la mise à jour, incrémente le compteur et détecte une grille inchangée. |
| `estTermine() const` | Retourne vrai si la limite d'itérations est atteinte ou si la grille est stable. |
| `estStable() const` | Indique si aucune cellule n'a changé lors du dernier tour exécuté. |
| `getGrille()` | Retourne une référence modifiable vers la grille. |
| `getGrille() const` | Retourne une référence constante vers la grille. |
| `getIteration() const` | Retourne le numéro de l'itération courante. |

**Attention :** la stabilité signifie que la grille ne change plus entre deux générations consécutives.

Un motif oscillant comme le Blinker n'est pas stable, même s'il revient périodiquement à une configuration précédente.

## 4.7 `Fichier.hpp` — classe `GestionFichier`

Regroupe les opérations de fichiers sous forme de méthodes statiques.

| Méthode | Rôle |
|---|---|
| `chargerGrille(Grille&, chemin)` | Lit les dimensions et les valeurs du fichier, vérifie leur validité puis applique les états à la grille. Retourne `true` si le chargement réussit. |
| `sauvegarderGrille(const Grille&, chemin)` | Écrit les dimensions puis la matrice de cellules dans un fichier. Retourne `true` si l'écriture réussit. |
| `creerDossier(chemin)` | Crée le dossier de sortie et ses éventuels parents. Retourne `false` en cas d'erreur. |

Le chargement utilise un tableau temporaire : la grille n'est modifiée qu'après validation de toutes les données.

Un fichier incomplet, contenant une valeur différente de 0 ou 1, des dimensions incompatibles ou des données supplémentaires est refusé.

## 4.8 `Interface.hpp`, `InterfaceConsole.hpp` et `InterfaceGraphique.hpp`

| Classe / méthode | Rôle |
|---|---|
| `Interface` | Classe abstraite commune aux interfaces. |
| `Interface::~Interface()` | Destructeur virtuel. |
| `Interface::lancer()` | Méthode virtuelle pure : chaque interface définit sa manière de lancer la simulation. |
| `InterfaceConsole(Jeu&, dossierSortie)` | Associe l'interface console au jeu et au dossier de résultats. |
| `InterfaceConsole::lancer()` | Crée le dossier, sauvegarde la génération initiale, exécute les générations jusqu'à l'arrêt et sauvegarde chaque résultat. |
| `InterfaceGraphique(Jeu&, cheminPolice, tailleCellule)` | Associe l'interface graphique au jeu, au chemin de la police et à la taille des cellules. |
| `InterfaceGraphique::lancer()` | Crée la fenêtre SFML, traite les événements, fait évoluer le jeu selon le temps et dessine la grille et le panneau de commandes. |

Les méthodes privées de l'interface graphique sont décrites dans la partie consacrée à `InterfaceGraphique.cpp`.

---

# 5. Implémentations — dossier `src/`

## 5.1 `Cellule.cpp`

| Fonction | Rôle détaillé |
|---|---|
| `Cellule::Cellule(...)` | Initialise les coordonnées et prend possession de l'état initial grâce à `std::move`. |
| `Cellule::getI()` | Renvoie la ligne de la cellule. |
| `Cellule::getJ()` | Renvoie la colonne de la cellule. |
| `Cellule::setEtat(...)` | Remplace l'objet d'état détenu par la cellule. L'ancien état est automatiquement détruit. |
| `Cellule::getEtat()` | Renvoie le pointeur brut obtenu avec `unique_ptr::get()`. La cellule reste propriétaire de l'objet. |
| `Cellule::estVivante()` | Interroge polymorphiquement l'état courant ; si aucun état n'est défini, renvoie `false`. |
| `Cellule::verifierEtat(...)` | Appelle la méthode virtuelle `verifier` de l'état courant. |

## 5.2 `Vivant.cpp` et `Mort.cpp`

| Fonction | Rôle détaillé |
|---|---|
| `Vivant::estVivant()` | Identifie l'état comme vivant. |
| `Vivant::verifier(...)` | Demande à la grille le nombre de voisins vivants, transmet `true` et ce nombre à la règle, puis remplace l'état par `Mort` si la survie n'est pas autorisée. |
| `Mort::estVivant()` | Identifie l'état comme mort. |
| `Mort::verifier(...)` | Compte les voisins, transmet `false` et ce nombre à la règle, puis remplace l'état par `Vivant` si une naissance est autorisée. |

## 5.3 `RegleConway.cpp`

| Fonction | Rôle détaillé |
|---|---|
| `RegleConway::doitVivre(...)` | Retourne vrai si une cellule vivante a 2 ou 3 voisins, ou si une cellule morte a exactement 3 voisins. Retourne faux dans tous les autres cas. |

## 5.4 `Grille.cpp`

| Fonction | Rôle détaillé |
|---|---|
| `Grille::Grille(m, n)` | Vérifie les dimensions, réserve la mémoire nécessaire puis construit les deux matrices avec des cellules mortes. |
| `Grille::getM()` | Renvoie le nombre de lignes. |
| `Grille::getN()` | Renvoie le nombre de colonnes. |
| `Grille::getCellule(i, j)` | Accède à la cellule avec `vector::at`, qui contrôle les bornes et peut déclencher une exception si l'indice est invalide. |
| `Grille::compterVoisinsVivants(i, j)` | Parcourt les décalages de ligne et de colonne de -1 à 1, ignore la cellule elle-même, ramène les indices dans la grille avec le modulo et compte les voisins vivants. |
| `Grille::preparerTour(regle)` | Synchronise d'abord le tampon avec la matrice courante, calcule ensuite les nouveaux états dans le tampon, puis compare les deux matrices pour détecter un changement. |
| `Grille::appliquerMiseAJour()` | Remplace les états de la matrice principale par ceux du tampon. |

## 5.5 `Jeu.cpp`

| Fonction | Rôle détaillé |
|---|---|
| `Jeu::Jeu(...)` | Initialise la grille, transfère la règle, initialise l'itération à zéro et vérifie les paramètres. |
| `Jeu::getGrille()` | Donne un accès modifiable à la grille. |
| `Jeu::getGrille() const` | Donne un accès en lecture seule à la grille. |
| `Jeu::estTermine()` | Vérifie si le nombre maximal d'itérations est atteint ou si le jeu est stable. |
| `Jeu::estStable()` | Renvoie l'indicateur de stabilité. |
| `Jeu::getIteration()` | Renvoie le compteur de générations. |
| `Jeu::executerTour()` | Ne fait rien si le jeu est déjà terminé. Sinon, calcule la génération suivante, l'applique, incrémente le compteur et marque le jeu stable si aucune cellule n'a changé. |

## 5.6 `Fichier.cpp`

| Fonction | Rôle détaillé |
|---|---|
| `GestionFichier::chargerGrille(...)` | Ouvre le fichier, lit les dimensions, vérifie leur correspondance avec la grille, lit toutes les valeurs dans un tableau temporaire, refuse les données invalides ou supplémentaires, puis applique les états. |
| `GestionFichier::sauvegarderGrille(...)` | Ouvre le fichier en écriture, écrit les dimensions puis chaque cellule sous forme de 0 ou 1, ferme le fichier et vérifie l'état de l'écriture. |
| `GestionFichier::creerDossier(...)` | Utilise `std::filesystem::create_directories` pour créer le dossier et remonte les éventuelles erreurs via `std::error_code`. |

## 5.7 `InterfaceConsole.cpp`

| Fonction | Rôle détaillé |
|---|---|
| `InterfaceConsole::InterfaceConsole(...)` | Conserve une référence vers le jeu et initialise le chemin du dossier de sortie. |
| `InterfaceConsole::lancer()` | Crée le dossier de sortie, sauvegarde l'état initial dans `iteration_0.txt`, exécute les tours tant que le jeu n'est pas terminé, sauvegarde chaque génération puis affiche si l'arrêt est dû à la stabilité ou à la limite d'itérations. |

Les fichiers produits suivent le nom `iteration_<numéro>.txt`.

Le dossier de sortie est construit dans `main.cpp` à partir du nom du fichier d'entrée, avec le suffixe `_out`.

## 5.8 `InterfaceGraphique.cpp`

### Constantes internes au fichier

| Constante | Valeur | Rôle |
|---|---:|---|
| `largeurPanneau` | 260 | Largeur du panneau latéral. |
| `intervalleInitialMs` | 100 | Délai initial entre deux générations automatiques. |
| `intervalleMinimumMs` | 20 | Délai minimal, donc vitesse maximale. |
| `intervalleMaximumMs` | 1000 | Délai maximal, donc vitesse minimale. |

### Méthodes

| Fonction | Rôle détaillé |
|---|---|
| `InterfaceGraphique::InterfaceGraphique(...)` | Conserve la référence vers le jeu, le chemin de police et une taille de cellule d'au moins un pixel. |
| `dessinerTexte(...)` | Construit un objet texte SFML, définit sa position et sa couleur, puis le dessine dans la fenêtre. |
| `dessinerGrille(...)` | Parcourt la grille, positionne un rectangle pour chaque cellule et choisit sa couleur selon qu'elle est vivante ou morte. |
| `dessinerPanneau(...)` | Dessine le panneau latéral, les commandes, l'état de la simulation et l'intervalle actuel. |
| `lancer()` | Calcule les dimensions de la fenêtre, ouvre la fenêtre SFML, charge la police, traite les événements clavier, déclenche les générations automatiques et redessine l'écran. |

### Commandes clavier réellement implémentées

| Touche | Action |
|---|---|
| Espace | Met en pause ou reprend la simulation si elle n'est pas terminée. |
| Flèche droite | Exécute une génération manuellement lorsque la simulation est en pause. |
| Flèche haut | Réduit le délai de 20 ms, sans descendre sous 20 ms. |
| Flèche bas | Augmente le délai de 20 ms, sans dépasser 1000 ms. |
| Échap | Ferme la fenêtre. |

La simulation commence automatiquement.

Lorsque le jeu est terminé, l'interface passe en pause et affiche le message de fin dans la console.

## 5.9 `main.cpp` — point d'entrée du programme

Les fonctions de ce fichier coordonnent les entrées utilisateur, la création du jeu et le choix de l'interface.

| Fonction | Rôle détaillé |
|---|---|
| `lireDimensions(nomFichier, lignes, colonnes)` | Ouvre le fichier et lit les deux dimensions de la grille. Refuse un fichier inaccessible ou des dimensions illisibles/non positives. |
| `creerJeu(nomFichier, lignes, colonnes, t_max)` | Construit un objet `Jeu` avec une règle de Conway, puis charge la grille depuis le fichier. Renvoie un pointeur nul si le chargement échoue. |
| `lancerModeGraphique(...)` | Crée le jeu, arrête la fonction si le chargement échoue, puis construit et lance `InterfaceGraphique`. |
| `lancerModeConsole(...)` | Crée le jeu, déduit un dossier de sortie à partir du nom du fichier d'entrée, puis construit et lance `InterfaceConsole`. |
| `main()` | Affiche le titre, demande le chemin du fichier, lit les dimensions, demande une limite d'itérations positive, propose le mode console ou graphique, puis propose de charger un autre fichier ou de quitter. |

**Comportement actuel :** le chemin du fichier est demandé interactivement dans la console. Le programme ne lit pas encore de chemin passé en argument de ligne de commande (`argc/argv`).

---

# 6. Tests — dossier `tests/`

Le programme de tests est indépendant de l'interface SFML. Il vérifie le moteur, les règles et la gestion des fichiers.

## 6.1 Outils de test dans `Test.cpp`

| Fonction / variable | Rôle |
|---|---|
| `totalTests` | Compte le nombre total de vérifications effectuées. |
| `testsReussis` | Compte le nombre de vérifications réussies. |
| `verifier(condition, message)` | Incrémente le compteur total, incrémente le compteur de réussite si la condition est vraie et affiche `[OK]` ou `[ECHEC]`. |
| `rendreVivante(grille, i, j)` | Remplace l'état de la cellule ciblée par un objet `Vivant`. |
| `rendreMorte(grille, i, j)` | Remplace l'état de la cellule ciblée par un objet `Mort`. |

## 6.2 Fonctions de test

| Fonction | Ce qu'elle vérifie |
|---|---|
| `testerReglesConway()` | Les cas de naissance, de survie et de mort : naissance avec 3 voisins, survie avec 2 ou 3 voisins, mort avec 1 ou 4 voisins et absence de naissance avec 2 voisins. |
| `testerEvolutionOscillateur()` | Le Blinker : trois cellules horizontales deviennent verticales après un tour, puis retrouvent leur position horizontale après deux tours. |
| `testerDetectionStabilite()` | Le bloc 2×2 reste inchangé, le jeu le détecte comme stable et s'arrête après le premier tour. |
| `testerArretNombreIterations()` | Le compteur atteint la limite fixée et le jeu s'arrête sans confondre cette limite avec une stabilité. |
| `testerGrilleVideStable()` | Une grille entièrement morte reste inchangée et est détectée comme stable après un tour. |
| `testerGestionFichiers()` | La création d'un dossier temporaire, le chargement d'une grille valide, la sauvegarde, le rechargement à l'identique, le rejet d'une valeur invalide et la préservation de la grille en cas d'échec de chargement. |
| `main()` dans `Test.cpp` | Lance toutes les fonctions de test, affiche le bilan et renvoie le code 0 si tous les tests réussissent, sinon 1. |

### Limite actuelle de la suite de tests

Le code de la grille gère les voisinages toriques, mais `Test.cpp` ne contient pas encore de test dédié qui vérifie explicitement le raccordement des bords.

## 6.3 Script `run_tests.sh`

Le script réalise les opérations suivantes :

1. `set -e` : arrête le script dès qu'une commande échoue.
2. `mkdir -p build/tests` : crée le dossier de sortie des exécutables de test s'il n'existe pas.
3. Compile `tests/Test.cpp` avec les fichiers du moteur nécessaires.
4. Produit l'exécutable `build/tests/test`.
5. Lance l'exécutable et affiche les résultats.

Depuis la racine du dépôt, lancer les tests avec :

```bash
bash tests/run_tests.sh
```

Le script de test ne compile pas l'interface graphique : il n'a donc pas besoin de lier SFML.

---

# 7. Format des fichiers de grille

Un fichier d'entrée contient d'abord le nombre de lignes et le nombre de colonnes, puis une valeur par cellule.

Exemple :

```text
3 4
0 1 0 0
1 1 1 0
0 0 1 0
```

- `1` représente une cellule vivante.
- `0` représente une cellule morte.
- Les dimensions doivent correspondre exactement au nombre de valeurs fournies.
- Le chargeur refuse les valeurs autres que 0 et 1, les données manquantes et les données supplémentaires.

La sauvegarde utilise le même format, ce qui permet de recharger une génération sauvegardée.

---

# 8. Compilation du programme

Le moteur et les deux interfaces sont compilés ensemble.

Avec un environnement disposant de SFML 3 et d'un compilateur compatible C++17, une commande de compilation depuis la racine du dépôt est :

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude \
    src/main.cpp src/Cellule.cpp src/Grille.cpp src/Jeu.cpp \
    src/Fichier.cpp src/InterfaceConsole.cpp src/InterfaceGraphique.cpp \
    src/Mort.cpp src/Vivant.cpp src/RegleConway.cpp \
    -lsfml-graphics -lsfml-window -lsfml-system \
    -o JeuDeLaVie
```

Puis lancer :

```bash
./JeuDeLaVie
```

La commande suppose que les dépendances SFML 3 sont installées et correctement accessibles au compilateur.

La police doit également être disponible au chemin configuré, par défaut `fonts/arial.ttf`.

---

# 9. Fonctionnement général d'une génération

1. L'interface demande au jeu d'exécuter un tour.
2. `Jeu::executerTour()` vérifie que la simulation n'est pas déjà terminée.
3. `Grille::preparerTour()` copie les états actuels dans le tampon.
4. Chaque cellule du tampon délègue sa vérification à son état (`Vivant` ou `Mort`).
5. L'état demande le nombre de voisins vivants à la grille.
6. La règle `RegleConway` décide du nouvel état.
7. La grille compare le tampon à la matrice courante pour détecter un changement.
8. `Grille::appliquerMiseAJour()` applique la génération calculée.
9. Le jeu incrémente le numéro d'itération et déclare la stabilité si aucun état n'a changé.
10. L'interface affiche ou sauvegarde le résultat.

Cette organisation garantit que toutes les cellules d'une génération sont évaluées à partir de la même génération précédente.

---

# 10. État de couverture documentaire

Cette documentation décrit les fonctions présentes dans les fichiers consultés de la branche `main`, y compris les fonctions utilitaires et les fonctions de test.

Elle décrit le comportement du code, mais ne constitue pas à elle seule une preuve que la compilation ou l'ensemble des tests ont été exécutés avec succès.

