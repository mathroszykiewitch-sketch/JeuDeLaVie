
set -e

mkdir -p build/tests

echo "Compilation des tests Jeu de la Vie"

g++ -std=c++17 -Wall -Wextra -Wpedantic \
-Iinclude \
tests/Test.cpp \
src/Cellule.cpp \
src/Grille.cpp \
src/Jeu.cpp \
src/Fichier.cpp \
src/Mort.cpp \
src/Vivant.cpp \
src/RegleConway.cpp \
-o build/tests/test

echo ""
echo "Compilation terminee."
echo ""

echo "Execution des tests"

./build/tests/test

echo ""
echo "Fin des tests"