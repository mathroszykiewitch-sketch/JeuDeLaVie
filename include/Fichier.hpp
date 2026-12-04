#ifndef FICHIER_HPP
#define FICHIER_HPP

// Inclusions
#include <string>
#include <filesystem>

class Grille;

// Classe gérant les fichiers
class GestionFichier {
public:
    static bool chargerGrille(Grille& grille, const std::string& chemin); // Charge la grille
    static bool sauvegarderGrille(const Grille& grille, const std::string& chemin); // Sauvegarde la grille
    static bool creerDossier(const std::filesystem::path& chemin); // Crée le dossier de sortie
};

#endif