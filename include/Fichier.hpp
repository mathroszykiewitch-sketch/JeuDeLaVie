#ifndef FICHIER_HPP
#define FICHIER_HPP

#include <string>
#include <filesystem>

class Grille;

// Classe responsable de toutes les opérations de fichiers.
class GestionFichier {
public:

    // Charge une grille depuis un fichier.
    static bool chargerGrille(Grille& grille, const std::string& chemin);

    // Sauvegarde une grille dans un fichier.
    static bool sauvegarderGrille(const Grille& grille, const std::string& chemin);

    // Crée un dossier de sortie.
    static bool creerDossier(const std::filesystem::path& chemin);
};

#endif