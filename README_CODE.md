# Documentation technique — Jeu de la Vie

Ce document complète le fichier `README.md` principal. Il présente l'organisation du projet, son architecture orientée objet, le rôle des fichiers sources et des fichiers d'en-tête, les bibliothèques utilisées, le fonctionnement des interfaces ainsi que les tests automatisés.

Le projet implémente le Jeu de la Vie de Conway en C++17. Il dispose de deux modes d'exécution distincts : une interface console et une interface graphique développée avec SFML. Il permet également de charger des configurations depuis des fichiers texte et de sauvegarder les générations successives.

---

# 1. Présentation du projet

Le Jeu de la Vie de Conway est un automate cellulaire dans lequel une grille évolue au fil des générations selon des règles précises.

Chaque cellule possède deux états possibles :
- Vivante ;
- Morte.

L'évolution d'une cellule dépend de son état actuel et du nombre de cellules vivantes parmi ses huit voisines.

## 1.1 Règles de Conway

Les règles appliquées sont les suivantes :

- Une cellule vivante survit si elle possède deux ou trois voisines vivantes.
- Une cellule morte devient vivante si elle possède exactement trois voisines vivantes.
- Dans tous les autres cas, la cellule est ou reste morte.

**Gestion des bords :**

Seules les cellules situées dans les limites de la grille sont prises en compte. Les bords opposés ne sont pas reliés : la grille n'est donc pas torique.

## 1.2 Modes d'exécution

Deux modes sont disponibles :

- **Mode console :** exécute automatiquement la simulation et sauvegarde chaque génération dans des fichiers texte.
- **Mode graphique :** affiche la grille dans une fenêtre SFML et permet de contrôler le déroulement de la simulation.

Les deux interfaces utilisent le même moteur de simulation, mais constituent deux choix distincts dans le menu. Elles ne fonctionnent donc pas simultanément.

---

# 2. Organisation du projet

Le projet est organisé en plusieurs dossiers afin de séparer les déclarations, les implémentations, les tests, les ressources et la documentation.

```text
JeuDeLaVie/
│
├── build/                                  # Fichiers générés lors de la compilation
│   ├── tests/
│   │   └── test                             # Exécutable des tests automatisés
│   └── JeuDeLaVie                            # Exécutable du programme principal
│
├── Diagrammes/                              # Diagrammes UML du projet
│   ├── DiagrammeActivité.md                 # Étapes du fonctionnement de l'application
│   ├── DiagrammeClasse.md                   # Classes, attributs, méthodes et relations
│   └── DiagrammeSequence.md                 # Interactions entre les objets
│
├── fonts/                                   # Ressources utilisées par l'interface graphique
│   └── arial.ttf                            # Police de caractères SFML
│
├── Grille1_out/                             # Résultats de la simulation de Grille1.txt
├── Grille2_out/                             # Résultats de la simulation de Grille2.txt
├── Grille3_out/                             # Résultats de la simulation de Grille3.txt
│
├── include/                                 # Déclarations des classes et interfaces
│   ├── Cellule.hpp                          # Gestion d'une cellule et de son état
│   ├── Etat.hpp                             # Classe abstraite des états
│   ├── Fichier.hpp                          # Déclaration de la gestion des fichiers
│   ├── Grille.hpp                           # Gestion de la grille
│   ├── Interface.hpp                        # Classe abstraite des interfaces
│   ├── InterfaceConsole.hpp                 # Interface console
│   ├── InterfaceGraphique.hpp               # Interface graphique SFML
│   ├── Jeu.hpp                              # Moteur de simulation
│   ├── Mort.hpp                             # État mort
│   ├── Regle.hpp                             # Classe abstraite des règles
│   ├── RegleConway.hpp                      # Règles de Conway
│   └── Vivant.hpp                           # État vivant
│
├── src/                                     # Implémentations des classes
│   ├── Cellule.cpp                          # Implémentation de Cellule
│   ├── Fichier.cpp                          # Implémentation de la gestion des fichiers
│   ├── Grille.cpp                           # Implémentation de la grille
│   ├── InterfaceConsole.cpp                 # Implémentation de l'interface console
│   ├── InterfaceGraphique.cpp               # Implémentation de l'interface graphique
│   ├── Jeu.cpp                              # Implémentation du moteur
│   ├── main.cpp                             # Point d'entrée du programme
│   ├── Mort.cpp                             # Implémentation de l'état mort
│   ├── RegleConway.cpp                      # Implémentation des règles de Conway
│   └── Vivant.cpp                           # Implémentation de l'état vivant
│
├── tests/                                   # Tests automatisés
│   ├── run_tests.sh                         # Script de compilation et d'exécution des tests
│   ├── Test.cpp                             # Programme de tests
│   └── TEST.md                              # Documentation des tests
│
├── git                                      # Fichier présent à la racine
│
├── Grille1.txt                              # Première configuration initiale
├── Grille2.txt                              # Deuxième configuration initiale
├── Grille3.txt                              # Troisième configuration initiale
├── Grille4.txt                              # Quatrième configuration initiale
├── Grille5.txt                              # Cinquième configuration initiale
│
├── JeuDeLaVie.sh                            # Script de compilation et de lancement
├── README_CODE.md                           # Documentation technique détaillée
└── README.md                                # Présentation générale et utilisation
```

## 2.1 Rôle des dossiers

| Dossier | Responsabilité |
|---|---|
| `include/` | Contient les fichiers d'en-tête `.hpp` et les déclarations des classes. |
| `src/` | Contient les implémentations `.cpp` et le point d'entrée du programme. |
| `tests/` | Regroupe les tests automatisés et leur script de lancement. |
| `Diagrammes/` | Contient les diagrammes UML du projet. |
| `fonts/` | Contient la police utilisée par l'interface graphique. |
| `build/` | Contient les exécutables générés lors de la compilation. |
| `GrilleX_out/` | Contient les générations sauvegardées par le mode console. |

## 2.2 Principaux fichiers sources

| Fichier | Responsabilité |
|---|---|
| `Cellule.cpp` | Gestion des cellules et de leur état. |
| `Vivant.cpp` | Comportement d'une cellule vivante. |
| `Mort.cpp` | Comportement d'une cellule morte. |
| `Grille.cpp` | Gestion de la grille et calcul des générations. |
| `RegleConway.cpp` | Application des règles de Conway. |
| `Jeu.cpp` | Gestion de la simulation et de ses conditions d'arrêt. |
| `Fichier.cpp` | Chargement, sauvegarde et gestion des dossiers. |
| `InterfaceConsole.cpp` | Gestion de l'affichage en console. |
| `InterfaceGraphique.cpp` | Gestion de l'affichage avec SFML. |
| `main.cpp` | Point d'entrée et orchestration du programme. |

## 2.3 Bibliothèques utilisées

Le projet utilise des bibliothèques de la bibliothèque standard C++ ainsi que la bibliothèque graphique SFML.

Les en-têtes standards ne nécessitent aucune installation supplémentaire.

| Import | Rôle |
|---|---|
| `<iostream>` | Entrées et sorties dans la console avec `std::cin`, `std::cout` et `std::cerr`. |
| `<fstream>` | Lecture et écriture de fichiers avec `std::ifstream` et `std::ofstream`. |
| `<string>` | Manipulation des chaînes de caractères et des chemins sous forme de texte. |
| `<limits>` | Accès aux limites des types, notamment pour gérer les saisies incorrectes. |
| `<filesystem>` | Manipulation des chemins, création de dossiers et gestion des fichiers temporaires. |
| `<memory>` | Gestion dynamique de la mémoire avec `std::unique_ptr` et `std::make_unique`. |
| `<utility>` | Transfert de propriété avec `std::move`. |
| `<vector>` | Stockage dynamique des cellules et des matrices. |
| `<stdexcept>` | Gestion des exceptions standard, notamment `std::invalid_argument`. |
| `<algorithm>` | Utilisation d'algorithmes génériques comme `std::min` et `std::max`. |
| `<optional>` | Gestion des événements SFML pouvant être présents ou absents. |

### Bibliothèque graphique SFML

| Import | Rôle |
|---|---|
| `<SFML/Graphics.hpp>` | Création de fenêtres, formes, textes, polices, couleurs et affichage graphique. |
| `<SFML/Window/Keyboard.hpp>` | Gestion des touches du clavier utilisées par l'interface. |

SFML permet de créer une fenêtre graphique, d'afficher les cellules et de gérer les événements clavier.

### Imports propres au projet

Les imports entre guillemets correspondent aux fichiers d'en-tête du projet.

| Import | Utilisation |
|---|---|
| `Cellule.hpp` | Déclarer et manipuler les cellules. |
| `Etat.hpp` | Utiliser l'abstraction des états. |
| `Fichier.hpp` | Accéder aux fonctions de chargement et de sauvegarde. |
| `Grille.hpp` | Accéder à la grille et à ses cellules. |
| `Interface.hpp` | Hériter de l'interface abstraite commune. |
| `InterfaceConsole.hpp` | Lancer le mode console. |
| `InterfaceGraphique.hpp` | Lancer le mode graphique. |
| `Jeu.hpp` | Accéder au moteur de simulation. |
| `Mort.hpp` et `Vivant.hpp` | Créer les deux états possibles d'une cellule. |
| `Regle.hpp` | Utiliser l'abstraction des règles. |
| `RegleConway.hpp` | Appliquer les règles classiques de Conway. |

Certains fichiers utilisent des déclarations anticipées, par exemple `class Grille;` ou `class Jeu;`.

Elles permettent d'indiquer au compilateur qu'une classe existe sans inclure immédiatement l'intégralité de son fichier d'en-tête. Cela limite les dépendances et évite certaines inclusions circulaires.

---

# 3. Architecture orientée objet

Le projet repose sur plusieurs principes fondamentaux de la programmation orientée objet :

- Encapsulation ;
- Héritage ;
- Polymorphisme ;
- Composition ;
- Gestion dynamique de la mémoire.

L'objectif est de séparer les responsabilités afin de rendre le programme plus lisible, évolutif et maintenable.

## 3.1 Répartition des responsabilités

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

## 3.2 Polymorphisme et gestion de la mémoire

Les états sont manipulés à travers des pointeurs intelligents `std::unique_ptr<Etat>`.

La règle est également possédée par un `std::unique_ptr<Regle>`.

Cette organisation permet de manipuler des objets concrets à travers une interface abstraite commune.

`std::unique_ptr` exprime une propriété unique : un objet possède un seul propriétaire. Sa destruction est automatiquement prise en charge lorsque le pointeur propriétaire disparaît ou est remplacé.

La classe `Cellule` est donc déplaçable, mais non copiable.

Cette gestion évite les copies accidentelles d'objets possédant une même ressource.

## 3.3 Séparation des responsabilités

Le projet distingue trois grandes parties :

- **Logique métier :** calcul des générations, états des cellules et règles.
- **Gestion des fichiers :** chargement et sauvegarde des grilles.
- **Interfaces utilisateur :** affichage console ou graphique.

Cette organisation permet notamment de faire évoluer l'affichage sans devoir réécrire les règles du jeu ou le moteur de simulation.

---

# 4. Fichiers d'en-tête — dossier `include/`

Les fichiers `.hpp` déclarent les classes, leurs attributs et leurs méthodes. Les définitions et les instructions exécutables se trouvent principalement dans les fichiers `.cpp` du dossier `src/`.

## 4.1 `Cellule.hpp` — classe `Cellule`

La classe `Cellule` représente une cellule individuelle de la grille.

Elle possède :
- Une coordonnée de ligne `i` ;
- Une coordonnée de colonne `j` ;
- Un état représenté par un pointeur intelligent `std::unique_ptr<Etat>`.

| Élément | Rôle |
|---|---|
| `Cellule(int i, int j, std::unique_ptr<Etat> initialEtat)` | Construit une cellule avec ses coordonnées et son état initial. |
| `~Cellule()` | Destructeur ; le pointeur intelligent libère automatiquement l'état. |
| `Cellule(Cellule&&)` | Autorise le déplacement d'une cellule. |
| `operator=(Cellule&&)` | Autorise l'affectation par déplacement. |
| Constructeur de copie supprimé | Empêche de copier une cellule qui possède un `unique_ptr`. |
| `getI() const` | Retourne la coordonnée de ligne. |
| `getJ() const` | Retourne la coordonnée de colonne. |
| `setEtat(...)` | Remplace l'état courant en transférant la propriété du nouvel état. |
| `getEtat() const` | Retourne un pointeur non propriétaire vers l'état actuel. |
| `estVivante() const` | Indique si la cellule est vivante. |
| `verifierEtat(...)` | Délègue la vérification de l'évolution à l'état courant. |

## 4.2 `Etat.hpp` — classe abstraite `Etat`

La classe abstraite `Etat` définit le comportement commun aux différents états possibles d'une cellule.

| Méthode | Rôle |
|---|---|
| `~Etat()` | Destructeur virtuel pour assurer la destruction correcte des classes dérivées. |
| `estVivant() const` | Méthode virtuelle pure indiquant si l'état correspond à une cellule vivante. |
| `verifier(...)` | Méthode virtuelle pure permettant de déterminer l'évolution de la cellule à partir de la grille et de la règle. |

La classe est abstraite : elle ne peut pas être instanciée directement.

## 4.3 `Vivant.hpp` et `Mort.hpp`

Ces deux classes héritent de `Etat` et représentent les états possibles d'une cellule.

| Classe | Méthode | Rôle |
|---|---|---|
| `Vivant` | `estVivant() const` | Retourne `true`. |
| `Vivant` | `verifier(...)` | Compte les voisins et vérifie si la cellule vivante survit. Si la règle ne l'autorise pas, son état devient `Mort`. |
| `Mort` | `estVivant() const` | Retourne `false`. |
| `Mort` | `verifier(...)` | Compte les voisins et vérifie si la cellule morte peut naître. Si la règle l'autorise, son état devient `Vivant`. |

Cette organisation permet à une cellule de déléguer son évolution à son état courant.

## 4.4 `Regle.hpp` et `RegleConway.hpp`

La classe abstraite `Regle` définit une interface commune aux différentes règles possibles.

Elle déclare notamment :

```cpp
virtual bool doitVivre(bool estActuellementVivante, int nbVoisins) const = 0;
```

| Classe | Méthode | Rôle |
|---|---|---|
| `Regle` | `~Regle()` | Destructeur virtuel. |
| `Regle` | `doitVivre(bool estActuellementVivante, int nbVoisins) const` | Détermine si la cellule doit être vivante à la génération suivante. |
| `RegleConway` | `doitVivre(...)` | Implémente les règles classiques de Conway. |

La classe `RegleConway` applique les conditions suivantes :
- Naissance avec exactement trois voisins ;
- Survie avec deux ou trois voisins ;
- Mort dans les autres cas.

La séparation entre les règles et le moteur permet de faire évoluer les règles du jeu sans modifier directement la gestion de la grille.

## 4.5 `Grille.hpp` — classe `Grille`

La classe `Grille` représente l'ensemble des cellules du jeu.

Elle utilise deux matrices :

- `matrice` : contient les cellules de la génération actuelle.
- `tamponMatrice` : contient les états calculés pour la génération suivante.

| Méthode | Rôle |
|---|---|
| `Grille(int m, int n)` | Construit une grille de `m` lignes et `n` colonnes. Les cellules sont initialisées mortes. Les dimensions non positives sont refusées. |
| `getM() const` | Retourne le nombre de lignes. |
| `getN() const` | Retourne le nombre de colonnes. |
| `getCellule(i, j)` | Retourne une référence vers une cellule. La version constante retourne une référence constante. |
| `compterVoisinsVivants(i, j) const` | Compte les cellules vivantes parmi les huit voisines. |
| `preparerTour(Regle&)` | Calcule les états de la génération suivante dans le tampon. |
| `appliquerMiseAJour()` | Applique les changements calculés à la matrice principale. |

Les accès aux cellules utilisent un contrôle des indices. Un indice invalide peut provoquer une exception.

### Pourquoi utiliser deux matrices ?

Toutes les cellules d'une génération doivent être évaluées à partir du même état précédent.

Si la matrice principale était directement modifiée pendant le parcours, les cellules évaluées en dernier pourraient prendre en compte des changements déjà effectués dans la génération en cours.

Le tampon permet donc de calculer entièrement la génération suivante avant de remplacer la génération actuelle.

Cette méthode garantit la cohérence du calcul.

## 4.6 `Jeu.hpp` — classe `Jeu`

La classe `Jeu` représente le moteur de simulation.

Elle possède notamment :
- Une grille ;
- Une règle ;
- Un compteur d'itérations ;
- Une limite maximale d'itérations `t_max` ;
- Un indicateur de stabilité.

| Méthode | Rôle |
|---|---|
| `Jeu(m, n, regleInitiale, t_max)` | Construit le jeu, initialise la grille et prend possession de la règle. |
| `executerTour()` | Exécute une génération si le jeu n'est pas terminé. |
| `estTermine() const` | Indique si la simulation doit s'arrêter. |
| `estStable() const` | Indique si la grille n'a pas changé au dernier tour. |
| `getGrille()` | Retourne une référence modifiable vers la grille. |
| `getGrille() const` | Retourne une référence constante vers la grille. |
| `getIteration() const` | Retourne le numéro de l'itération actuelle. |

Le jeu s'arrête lorsque l'une des deux conditions suivantes est atteinte :
- La grille devient stable ;
- Le nombre maximal d'itérations est atteint.

Il est important de distinguer stabilité et périodicité.

Une grille stable conserve exactement la même configuration d'une génération à l'autre. Un oscillateur peut retrouver une configuration précédente après plusieurs générations sans être considéré comme stable.

## 4.7 `Fichier.hpp` — classe `GestionFichier`

La classe `GestionFichier` centralise les opérations liées aux fichiers.

Elle possède trois méthodes statiques :

| Méthode | Rôle |
|---|---|
| `chargerGrille(Grille&, chemin)` | Charge une configuration depuis un fichier. |
| `sauvegarderGrille(const Grille&, chemin)` | Sauvegarde une configuration dans un fichier. |
| `creerDossier(chemin)` | Crée un dossier de résultats. |

Le chargement repose sur une validation des données avant leur application.

Les fichiers sont notamment contrôlés pour vérifier :
- Leur accessibilité ;
- La validité des dimensions ;
- La présence de toutes les valeurs attendues ;
- La validité des états des cellules (`0` ou `1`) ;
- L'absence de données supplémentaires.

Les données sont d'abord lues temporairement. La grille n'est modifiée qu'après validation complète du contenu. Cela évite de laisser une grille partiellement modifiée en cas d'erreur.

## 4.8 `Interface.hpp`, `InterfaceConsole.hpp` et `InterfaceGraphique.hpp`

La classe abstraite `Interface` définit un contrat commun aux différents modes d'affichage.

Elle déclare notamment :

```cpp
virtual void lancer() = 0;
```

Les classes `InterfaceConsole` et `InterfaceGraphique` héritent de cette classe.

Elles conservent chacune une référence vers un objet `Jeu`, ce qui leur permet d'utiliser le même moteur de simulation.

| Classe / méthode | Rôle |
|---|---|
| `Interface` | Classe abstraite commune aux interfaces. |
| `Interface::~Interface()` | Destructeur virtuel. |
| `Interface::lancer()` | Méthode virtuelle pure permettant de lancer une interface. |
| `InterfaceConsole(Jeu&, dossierSortie)` | Associe l'interface console au jeu et au dossier de résultats. |
| `InterfaceConsole::lancer()` | Lance automatiquement la simulation et sauvegarde les générations. |
| `InterfaceGraphique(Jeu&, cheminPolice, tailleCellule)` | Associe l'interface graphique au jeu, à la police et à la taille des cellules. |
| `InterfaceGraphique::lancer()` | Crée la fenêtre SFML, traite les événements et affiche la grille. |

---

# 5. Implémentations — dossier `src/`

Les fichiers `.cpp` contiennent les définitions des méthodes déclarées dans les fichiers `.hpp`.

## 5.1 `Cellule.cpp`

| Fonction | Rôle détaillé |
|---|---|
| `Cellule::Cellule(...)` | Initialise les coordonnées et prend possession de l'état initial grâce à `std::move`. |
| `Cellule::getI()` | Renvoie la ligne de la cellule. |
| `Cellule::getJ()` | Renvoie la colonne de la cellule. |
| `Cellule::setEtat(...)` | Remplace l'objet d'état détenu par la cellule. L'ancien état est automatiquement détruit. |
| `Cellule::getEtat()` | Renvoie un pointeur brut obtenu avec `unique_ptr::get()`. La cellule reste propriétaire de l'objet. |
| `Cellule::estVivante()` | Interroge polymorphiquement l'état courant. |
| `Cellule::verifierEtat(...)` | Appelle la méthode virtuelle `verifier` de l'état courant. |

## 5.2 `Vivant.cpp` et `Mort.cpp`

| Fonction | Rôle détaillé |
|---|---|
| `Vivant::estVivant()` | Identifie l'état comme vivant. |
| `Vivant::verifier(...)` | Demande à la grille le nombre de voisins vivants, transmet l'état actuel et ce nombre à la règle, puis remplace l'état par `Mort` si la survie n'est pas autorisée. |
| `Mort::estVivant()` | Identifie l'état comme mort. |
| `Mort::verifier(...)` | Compte les voisins, transmet l'état actuel et ce nombre à la règle, puis remplace l'état par `Vivant` si une naissance est autorisée. |

## 5.3 `RegleConway.cpp`

| Fonction | Rôle détaillé |
|---|---|
| `RegleConway::doitVivre(...)` | Retourne vrai si une cellule vivante possède deux ou trois voisins, ou si une cellule morte possède exactement trois voisins. Retourne faux dans les autres cas. |

## 5.4 `Grille.cpp`

| Fonction | Rôle détaillé |
|---|---|
| `Grille::Grille(m, n)` | Vérifie les dimensions, réserve la mémoire nécessaire et construit les deux matrices avec des cellules mortes. |
| `Grille::getM()` | Renvoie le nombre de lignes. |
| `Grille::getN()` | Renvoie le nombre de colonnes. |
| `Grille::getCellule(i, j)` | Accède à une cellule en contrôlant les indices. |
| `Grille::compterVoisinsVivants(i, j)` | Parcourt les huit positions voisines et compte les cellules vivantes. Les positions situées hors des limites de la grille sont ignorées. |
| `Grille::preparerTour(regle)` | Synchronise le tampon avec la matrice courante, calcule les nouveaux états dans le tampon, puis détecte si au moins une cellule a changé. |
| `Grille::appliquerMiseAJour()` | Applique les états calculés dans le tampon à la matrice principale. |

## 5.5 `Jeu.cpp`

| Fonction | Rôle détaillé |
|---|---|
| `Jeu::Jeu(...)` | Initialise la grille, transfère la propriété de la règle, initialise le compteur à zéro et vérifie les paramètres. |
| `Jeu::getGrille()` | Donne un accès modifiable à la grille. |
| `Jeu::getGrille() const` | Donne un accès en lecture seule à la grille. |
| `Jeu::estTermine()` | Vérifie si le nombre maximal d'itérations est atteint ou si le jeu est stable. |
| `Jeu::estStable()` | Renvoie l'indicateur de stabilité. |
| `Jeu::getIteration()` | Renvoie le compteur de générations. |
| `Jeu::executerTour()` | Vérifie que le jeu n'est pas terminé, calcule la génération suivante, applique la mise à jour, incrémente le compteur et détecte la stabilité. |

## 5.6 `Fichier.cpp`

| Fonction | Rôle détaillé |
|---|---|
| `GestionFichier::chargerGrille(...)` | Ouvre le fichier, lit les dimensions, vérifie leur correspondance avec la grille, lit les valeurs dans un tableau temporaire, refuse les données invalides ou supplémentaires, puis applique les états. |
| `GestionFichier::sauvegarderGrille(...)` | Écrit les dimensions puis chaque cellule sous forme de `0` ou `1`. Vérifie que l'écriture s'est correctement déroulée. |
| `GestionFichier::creerDossier(...)` | Utilise `std::filesystem` pour créer le dossier de sortie et ses éventuels parents. |

## 5.7 `InterfaceConsole.cpp`

L'interface console est chargée de l'exécution automatique de la simulation.

| Fonction | Rôle détaillé |
|---|---|
| `InterfaceConsole::InterfaceConsole(...)` | Conserve une référence vers le jeu et initialise le chemin du dossier de sortie. |
| `InterfaceConsole::lancer()` | Crée le dossier de sortie, sauvegarde la configuration initiale, exécute les générations successives, sauvegarde chaque résultat puis affiche le bilan de la simulation. |

Les fichiers produits suivent le format :

```text
iteration_0.txt
iteration_1.txt
iteration_2.txt
...
```

La première sauvegarde correspond à la configuration initiale.

Le dossier de sortie est construit à partir du nom du fichier d'entrée auquel est ajouté le suffixe `_out`.

Par exemple, pour `Grille1.txt`, le programme crée le dossier `Grille1_out/`.

## 5.8 `InterfaceGraphique.cpp`

L'interface graphique utilise la bibliothèque SFML.

Elle est chargée de :
- Créer la fenêtre graphique ;
- Afficher la grille ;
- Dessiner les cellules vivantes et mortes ;
- Afficher les informations de simulation ;
- Gérer les événements clavier ;
- Contrôler le déroulement de la simulation.

La police est chargée depuis `fonts/arial.ttf`.

### Méthodes principales

| Fonction | Rôle détaillé |
|---|---|
| `InterfaceGraphique::InterfaceGraphique(...)` | Conserve la référence vers le jeu, le chemin de police et la taille des cellules. |
| `dessinerTexte(...)` | Construit un objet texte SFML, définit sa position et sa couleur, puis le dessine. |
| `dessinerGrille(...)` | Parcourt la grille, positionne un rectangle pour chaque cellule et choisit sa représentation selon son état. |
| `dessinerPanneau(...)` | Affiche les informations de simulation et les commandes disponibles. |
| `lancer()` | Calcule les dimensions de la fenêtre, ouvre la fenêtre SFML, charge la police, traite les événements clavier, déclenche les générations automatiques et redessine l'écran. |

### Commandes clavier

| Touche | Action |
|---|---|
| Espace | Met en pause ou reprend la simulation. |
| Flèche droite | Exécute une génération manuellement lorsque la simulation est en pause. |
| Flèche haut | Accélère la simulation. |
| Flèche bas | Ralentit la simulation. |
| Échap | Ferme la fenêtre. |

L'intervalle initial entre deux générations est de 100 ms.

La vitesse peut être ajustée par incréments de 10 ms, avec une limite minimale de 10 ms et une limite maximale de 2 000 ms.

La simulation commence automatiquement.

Lorsque le jeu est terminé, l'interface passe en pause et un message de fin est affiché dans la console.

## 5.9 `main.cpp` — point d'entrée du programme

Le fichier `main.cpp` constitue le point d'entrée de l'application.

Il assure la coordination des différentes étapes nécessaires au lancement.

Il permet notamment :
- De récupérer le fichier de grille fourni en argument ;
- De demander un chemin de fichier si aucun argument n'est fourni ;
- De lire les dimensions de la grille ;
- De construire le moteur de simulation ;
- De charger la configuration initiale ;
- De proposer le choix du mode console ou graphique ;
- De permettre le chargement d'un autre fichier après une simulation.

### Fonctions principales

| Fonction | Rôle |
|---|---|
| `lireDimensions(...)` | Ouvre le fichier et récupère les dimensions de la grille. |
| `creerJeu(...)` | Construit un objet `Jeu` avec une règle de Conway, puis charge la configuration initiale. |
| `lancerModeGraphique(...)` | Crée le jeu, puis construit et lance `InterfaceGraphique`. |
| `lancerModeConsole(...)` | Crée le jeu, déduit le dossier de sortie à partir du nom du fichier, puis construit et lance `InterfaceConsole`. |
| `main()` | Coordonne les entrées utilisateur, le chargement des fichiers, le choix du mode et le lancement des simulations. |

Le programme accepte au maximum un argument facultatif.

Exemple sans argument :

```bash
./JeuDeLaVie
```

Le chemin du fichier est alors demandé dans la console.

Exemple avec argument :

```bash
./JeuDeLaVie Grille1.txt
```

Le fichier indiqué est directement utilisé.

Pour chaque simulation, l'utilisateur choisit un seul mode d'affichage : console ou graphique.

---

# 6. Tests automatisés — dossier `tests/`

Les tests sont regroupés dans le fichier `tests/Test.cpp`.

Ils permettent de vérifier le fonctionnement du moteur, l'application des règles de Conway et la gestion des fichiers.

Les tests ne nécessitent pas le lancement de l'interface graphique.

## 6.1 Outils communs

Plusieurs fonctions facilitent l'écriture et l'organisation des tests.

| Fonction / variable | Rôle |
|---|---|
| `totalTests` | Compte le nombre total de vérifications. |
| `testsReussis` | Compte le nombre de vérifications réussies. |
| `verifier(condition, message)` | Vérifie une condition et affiche le résultat. |
| `afficherTitre(titre)` | Affiche le titre d'une section de tests. |
| `rendreVivante(...)` | Rend une cellule vivante. |
| `rendreMorte(...)` | Rend une cellule morte. |
| `initialiserGrille(...)` | Initialise une grille à partir d'une matrice. |
| `testerEvolution(...)` | Vérifie l'évolution d'une configuration pendant un nombre défini de générations. |

La fonction générique `testerEvolution()` permet de regrouper plusieurs scénarios de simulation sans réécrire la logique de vérification pour chaque configuration.

## 6.2 Tests des configurations génériques

La fonction `testerConfigurationsGeneriques()` regroupe les tests de plusieurs configurations représentatives.

### Oscillateur : Blinker

Le Blinker est un oscillateur de période deux.

Les vérifications portent sur :
- Le passage d'une configuration horizontale à une configuration verticale après une génération ;
- Le retour à la configuration horizontale initiale après deux générations.

### Bloc stable

Un bloc de quatre cellules vivantes disposées en carré conserve sa configuration.

Le test vérifie que cette configuration reste identique après plusieurs générations.

### Grille vide

Une grille entièrement composée de cellules mortes reste vide après plusieurs générations.

### Cellule isolée

Une cellule vivante sans voisine meurt à la génération suivante.

## 6.3 Tests des règles de Conway

La fonction `testerReglesConway()` vérifie directement les conditions de naissance et de survie.

Les scénarios testés sont :
- Naissance avec exactement trois voisins ;
- Survie avec deux voisins ;
- Survie avec trois voisins ;
- Mort par sous-population ;
- Mort par surpopulation ;
- Absence de naissance avec deux voisins.

## 6.4 Tests du comportement du moteur

La fonction `testerComportementJeu()` vérifie le comportement général de la classe `Jeu`.

Trois situations sont étudiées.

**Stabilité :**
- Détection d'un bloc stable ;
- Arrêt automatique de la simulation ;
- Vérification du compteur d'itérations.

**Oscillateur :**
- Vérification qu'un oscillateur n'est pas considéré comme stable ;
- Vérification que la simulation continue ;
- Vérification du compteur après deux générations.

**Limite maximale :**
- Vérification que le compteur atteint `t_max` ;
- Vérification de l'arrêt de la simulation ;
- Vérification que cet arrêt n'est pas confondu avec une stabilité.

## 6.5 Tests de gestion des fichiers

La fonction `testerGestionFichiers()` vérifie les principales opérations de lecture et d'écriture.

Les scénarios testés sont :
- Création d'un dossier temporaire ;
- Chargement d'une grille valide ;
- Lecture correcte des cellules ;
- Sauvegarde d'une grille ;
- Rechargement d'une grille sauvegardée ;
- Comparaison entre la grille initiale et la grille rechargée ;
- Rejet d'un fichier contenant une valeur invalide ;
- Vérification que la grille reste inchangée après un chargement invalide.

Les fichiers temporaires sont supprimés à la fin des tests.

## 6.6 Bilan des tests

La fonction `afficherResultats()` affiche :
- Le nombre total de tests ;
- Le nombre de tests réussis ;
- Le nombre de tests échoués.

Le programme renvoie :
- `0` lorsque toutes les vérifications réussissent ;
- `1` lorsqu'au moins une vérification échoue.

## 6.7 Script `run_tests.sh`

Le script réalise les opérations suivantes :

1. Prépare le dossier `build/tests/`.
2. Compile le programme de tests et les fichiers nécessaires au moteur.
3. Génère l'exécutable `build/tests/test`.
4. Lance l'exécutable et affiche les résultats.

La compilation utilise C++17 et les options :

```bash
-std=c++17 -Wall -Wextra -Wpedantic
```

Depuis la racine du projet, lancer les tests avec :

```bash
bash tests/run_tests.sh
```

Le script de test ne compile pas l'interface graphique : il n'a donc pas besoin de lier SFML.

---

# 7. Format des fichiers de grille

Les fichiers de configuration utilisent un format texte simple.

Ils contiennent :
1. Le nombre de lignes ;
2. Le nombre de colonnes ;
3. Les valeurs des cellules.

Chaque cellule est représentée par :
- `0` : cellule morte ;
- `1` : cellule vivante.

Exemple :

```text
3 4
0 1 0 0
1 1 1 0
0 0 1 0
```

Dans cet exemple, la grille contient trois lignes et quatre colonnes.

Le nombre de valeurs doit correspondre exactement aux dimensions annoncées.

Le chargement refuse notamment :
- Les fichiers inaccessibles ;
- Les dimensions invalides ou incompatibles ;
- Les valeurs différentes de `0` et `1` ;
- Les données manquantes ;
- Les données supplémentaires.

La sauvegarde utilise le même format, ce qui permet de recharger une génération.

---

# 8. Compilation et lancement

## 8.1 Utilisation du script

Le projet contient un script permettant de compiler et de lancer automatiquement l'application sous Linux.

Depuis la racine du projet :

```bash
bash JeuDeLaVie.sh
```

Le script vérifie la présence des éléments nécessaires :
- `g++` ;
- `pkg-config` ;
- Les bibliothèques SFML nécessaires.

Il compile les fichiers sources en C++17 avec les options :

```bash
-std=c++17 -Wall -Wextra -Wpedantic
```

L'exécutable est généré dans le dossier `build/`.

Pour lancer directement une grille :

```bash
bash JeuDeLaVie.sh Grille1.txt
```

## 8.2 Compilation manuelle

Une compilation manuelle est également possible avec un compilateur compatible C++17 et les bibliothèques SFML installées.

Exemple :

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude \
    src/main.cpp src/Cellule.cpp src/Grille.cpp src/Jeu.cpp \
    src/Fichier.cpp src/InterfaceConsole.cpp src/InterfaceGraphique.cpp \
    src/Mort.cpp src/Vivant.cpp src/RegleConway.cpp \
    -lsfml-graphics -lsfml-window -lsfml-system \
    -o JeuDeLaVie
```

Puis :

```bash
./JeuDeLaVie
```

Le lancement doit être effectué depuis un répertoire permettant notamment de retrouver le fichier `fonts/arial.ttf`.

---

# 9. Fonctionnement général d'une génération

Le calcul d'une génération suit plusieurs étapes :

1. L'interface demande au moteur d'exécuter un tour.
2. `Jeu::executerTour()` vérifie que la simulation n'est pas terminée.
3. `Grille::preparerTour()` prépare le calcul de la génération suivante.
4. Chaque cellule est évaluée à partir de son état actuel.
5. Le nombre de voisines vivantes est calculé.
6. La règle de Conway détermine le nouvel état de la cellule.
7. Les résultats sont stockés dans le tampon.
8. La grille détermine si au moins une cellule a changé.
9. `Grille::appliquerMiseAJour()` applique les nouveaux états.
10. Le compteur d'itérations est incrémenté.
11. Le moteur détermine si la grille est stable ou si la limite maximale est atteinte.
12. L'interface affiche ou sauvegarde le résultat.

Cette organisation garantit que toutes les cellules sont évaluées à partir de la même génération précédente.

---

# 10. Diagrammes UML

Le dossier `Diagrammes/` contient les représentations UML du projet.

Il regroupe les diagrammes suivants :

- **Diagramme de classes :** représente les classes, leurs attributs, leurs méthodes et leurs relations.
- **Diagramme de séquence :** représente les échanges entre les objets lors du déroulement d'une simulation.
- **Diagramme d'activité :** représente les principales étapes du fonctionnement de l'application.

Ces diagrammes complètent la documentation technique et permettent de visualiser l'architecture ainsi que le fonctionnement général du programme.

---

# 11. Conclusion

Le projet repose sur une architecture orientée objet organisée autour d'un moteur de simulation indépendant des interfaces.

La séparation des responsabilités entre les cellules, les états, les règles, la grille, le jeu, la gestion des fichiers et les interfaces permet de conserver un code structuré et évolutif.

L'utilisation du polymorphisme facilite l'évolution des états, des règles et des interfaces. La gestion dynamique de la mémoire avec `std::unique_ptr` permet de maîtriser la propriété des objets.

Les tests automatisés vérifient les principales règles et situations de simulation, tandis que les diagrammes UML apportent une représentation complémentaire de la conception.

L'ensemble constitue une application modulaire du Jeu de la Vie de Conway, développée en C++17 avec une interface graphique reposant sur SFML.