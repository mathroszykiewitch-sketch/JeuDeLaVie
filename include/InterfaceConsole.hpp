#ifndef INTERFACE_CONSOLE_HPP
#define INTERFACE_CONSOLE_HPP

#include <string>
#include <filesystem>

#include "Interface.hpp"

class Jeu;

// Interface console : délègue l'exécution et les sauvegardes au jeu actuel.
class InterfaceConsole : public Interface {
private:
    Jeu& jeu;
    std::filesystem::path dossierSortie;

public:
    InterfaceConsole(Jeu& jeu, const std::string& dossierSortie);
    void lancer() override;
};

#endif
