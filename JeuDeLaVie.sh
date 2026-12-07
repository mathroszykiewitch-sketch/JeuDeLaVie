#!/usr/bin/env bash
set -Eeuo pipefail

# Compilation
ROOT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$ROOT_DIR/build"
EXECUTABLE="$BUILD_DIR/JeuDeLaVie"

cd "$ROOT_DIR"

echo "__________________________________________"
echo "       COMPILATION DU JEU DE LA VIE"
echo "__________________________________________"

# Vérification du compilateur
if ! command -v g++ >/dev/null 2>&1; then
    echo "ERREUR : g++ n'est pas installé."
    echo "Installe-le avec : sudo apt install g++"
    exit 1
fi

# Vérification de pkg-config
if ! command -v pkg-config >/dev/null 2>&1; then
    echo "ERREUR : pkg-config n'est pas installé."
    echo "Installe-le avec : sudo apt install pkg-config"
    exit 1
fi

# Vérification de SFML
if ! pkg-config --exists sfml-graphics sfml-window sfml-system; then
    echo "ERREUR : les bibliothèques SFML nécessaires sont introuvables."
    echo "Sur Ubuntu / Debian, installe-les avec :"
    echo "sudo apt update"
    echo "sudo apt install libsfml-dev"
    exit 1
fi

# Récupération automatique
mapfile -t SOURCES < <(find "$ROOT_DIR/src" -maxdepth 1 -type f -name '*.cpp' | sort)

if [[ ${#SOURCES[@]} -eq 0 ]]; then
    echo "ERREUR : aucun fichier .cpp trouvé dans src/."
    exit 1
fi

mkdir -p "$BUILD_DIR"

echo "Fichiers sources détectés : ${#SOURCES[@]}"
echo "Compilation en cours..."

g++ \
    -std=c++17 \
    -Wall -Wextra -Wpedantic \
    -I"$ROOT_DIR/include" \
    "${SOURCES[@]}" \
    -o "$EXECUTABLE" \
    $(pkg-config --cflags --libs sfml-graphics sfml-window sfml-system)

echo
echo "Compilation réussie."
echo "__________________________________________"
echo "          LANCEMENT DU JEU"
echo "__________________________________________"

# L'exécution depuis la racine permet de retrouver fonts/ et les fichiers de grille.
if [[ $# -gt 1 ]]; then
    echo "Utilisation : $0 [fichier_de_grille.txt]"
    exit 1
elif [[ $# -eq 1 ]]; then
    if [[ ! -f "$1" ]]; then
        echo "ERREUR : fichier introuvable : $1"
        exit 1
    fi
    exec "$EXECUTABLE" "$1"
else
    exec "$EXECUTABLE"
fi
