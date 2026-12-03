#pragma once
#include <string>
#include "jeu/Grille.hpp"
namespace jeu {
class EntreesSorties {
public:
    static Grille lireGrille(const std::string& chemin);
    static void enregistrerGrille(const Grille& grille, const std::string& chemin);
    static void afficherGrille(const Grille& grille);
};
}
