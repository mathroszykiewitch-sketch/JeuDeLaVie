# Tests automatisés - Jeu de la Vie

Ce dossier contient une suite de tests permettant de vérifier le fonctionnement du moteur du Jeu de la Vie.

## Prérequis

- Linux ou environnement compatible Bash
- GCC
- Support du C++17
- Les fichiers sources du projet

Les tests ne nécessitent pas SFML.

## Contenu

### TestSuite.cpp

Contient les tests suivants :

- Vérification des règles de Conway.
- Évolution d'un oscillateur Blinker.
- Détection de stabilité.
- Arrêt au nombre maximal d'itérations.
- Détection d'une grille vide stable.
- Chargement et sauvegarde des grilles.
- Rejet des fichiers invalides.

### run_tests.sh

Script automatisant la compilation et l'exécution des tests.

## Exécution

Depuis la racine du projet :

```bash
chmod +x tests/run_tests.sh
./tests/run_tests.sh