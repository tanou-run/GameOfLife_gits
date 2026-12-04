#pragma once

#include "jeu/Grille.hpp"

namespace jeu {

// Fournit des fonctions pour placer des motifs connus sur une grille.
class Motif {
public:
    static void placerPlaneur(Grille& grille, int ligne, int colonne);
    static void placerClignotant(Grille& grille, int ligne, int colonne);
    static void placerBloc(Grille& grille, int ligne, int colonne);
};

} // namespace jeu
