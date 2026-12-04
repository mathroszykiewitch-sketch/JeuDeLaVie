#ifndef INTERFACE_CONSOLE_HPP
#define INTERFACE_CONSOLE_HPP

// Inclusions
#include <string>
#include <filesystem>

#include "Interface.hpp"

class Jeu;

// Classe héritant d'Interface chargée de l'affichage sur la console
class InterfaceConsole : public Interface {
private:
    Jeu& jeu; // Jeu
    std::filesystem::path dossierSortie; // Dossier de sortie

public:
    InterfaceConsole(Jeu& jeu, const std::string& dossierSortie); // Constructeur
    void lancer() override; // Lancement
};

#endif
