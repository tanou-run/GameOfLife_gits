#pragma once
#include <string>
#include "jeu/Grille.hpp"
namespace jeu {
class Motif {
public:
    static void placerPlaneur(Grille& grille, int ligne, int colonne);
    static void placerClignotant(Grille& grille, int ligne, int colonne);
    static void placerBloc(Grille& grille, int ligne, int colonne);
};
}
