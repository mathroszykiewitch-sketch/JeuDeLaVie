//Inclusion
#include "Grille.hpp"
#include "Vivant.hpp"
#include "Mort.hpp"
#include <fstream> // Inclusion pour écrire dans les fichiers
#include <iostream> // Inclusion pour afficher des lessages

//Constructeur
Grille::Grille(int m, int n) {
    this->m = m;
    this->n = n;

    matrice.resize(m); // Redimensionne la matrice principale
    tamponMatrice.resize(m); // Redimensionne également le tampon.

    for (int i = 0; i < m; ++i) {
        matrice[i].reserve(n); //Reserve la mémoire pour une cellule
        tamponMatrice[i].reserve(n); //Reserve la mémoire pour une cellule

        for (int j = 0; j < n; ++j) {
            matrice[i].emplace_back(i, j, new Mort()); //Ajoute une cellule morte
            tamponMatrice[i].emplace_back(i, j, new Mort()); //Ajoute une cellule morte
        }
    }
}

//Getters retournant le nombre de lignes et de colonnes
int Grille::getM() const { 
    return m; 
}

int Grille::getN() const { 
    return n; 
}

//Retourne la position d'une cellule dans la matrice
Cellule& Grille::getCellule(int i, int j) {
    return matrice[i][j];
}

//Lis la cellule sans la modifier
const Cellule& Grille::getCellule(int i, int j) const {
    return matrice[i][j];
}

//Compte les voisins vivants de la cellule
int Grille::compterVoisinsVivants(int i, int j) const {
    int count = 0; //initialiser à 0

    //Règles de parcours : 
    // -1 = ligne/colonne précédente
    // 0 = même ligne/colonne
    // 1 = ligne/colonne suivante

    for (int di = -1; di <= 1; ++di)  { // on parcours les lignes
        for (int dj = -1; dj <= 1; ++dj) { // on parcours les colonnes
            if (di == 0 && dj == 0) continue; // on se trouve dans la cellule donc on ne la prends pas en compte

            //Calcul de la ligne du voisin
            int ni = (i + di + m) % m;
            int nj = (j + dj + n) % n;

            //si le voisin est vivant, on augmente le conteur
            if (matrice[ni][nj].estVivante()) {
                count++;
            }
        }
    }
    return count; // renvoie le nombre total de vivants
}

// Prépare le tour du jeu et détecte la stabilité
bool Grille::preparerTour(Regle& regle) {

    // Copier la grille actuelle dans le tampon
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {

            bool vivante = matrice[i][j].estVivante();

            tamponMatrice[i][j].setEtat(
                vivante
                    ? static_cast<Etat*>(new Vivant())
                    : static_cast<Etat*>(new Mort())
            );
        }
    }

    // Calculer les prochains états dans le tampon
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {

            tamponMatrice[i][j].verifierEtat(
                *this, i, j, regle
            );
        }
    }

    // Vérifier si au moins une cellule change d'état
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {

            if (matrice[i][j].estVivante() !=
                tamponMatrice[i][j].estVivante()) {

                return true;
            }
        }
    }

    // Aucune cellule n'a changé : la grille est stable
    return false;
}

//Appliquer les changements du tampon à la matrice principale
void Grille::appliquerMiseAJour() {
    //Parcours toutes les lignes
    for (int i = 0; i < m; ++i) {
        //Parcours toutes les colonnes
        for (int j = 0; j < n; ++j) {
            
            //Récupère l'état de la cellule
            bool vivanteTampon = tamponMatrice[i][j].estVivante();
            //Remplace l'état de la matrice par l'état du tampon
            matrice[i][j].setEtat(vivanteTampon ? static_cast<Etat*>(new Vivant()) : static_cast<Etat*>(new Mort()));
        }
    }
}

void Grille::sauvegarder(const std::string& chemin) const {

    std::ofstream fichier(chemin);

    fichier << m << " " << n << "\n";

    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            fichier << (matrice[i][j].estVivante() ? "1" : "0") << " ";
        }
        fichier << "\n";
    }

    fichier.close();
}
