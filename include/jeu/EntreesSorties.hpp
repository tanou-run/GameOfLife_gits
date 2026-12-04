#pragma once

#include <string>

#include "jeu/Grille.hpp"

namespace jeu {

// Regroupe les operations de lecture, d'ecriture et d'affichage des grilles.
class EntreesSorties {
public:
    static Grille lireGrille(const std::string& chemin);
    static void enregistrerGrille(
        const Grille& grille,
        const std::string& chemin
    );
    static void afficherGrille(const Grille& grille);
};

} // namespace jeu
