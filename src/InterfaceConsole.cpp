#include "InterfaceConsole.hpp"
#include "Jeu.hpp"

InterfaceConsole::InterfaceConsole(Jeu& jeu, const std::string& dossierSortie)
    : jeu(jeu), dossierSortie(dossierSortie) {
}

void InterfaceConsole::lancer() {
    jeu.executerModeConsole(dossierSortie);
}