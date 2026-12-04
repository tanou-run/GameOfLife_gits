#include "jeu/Motif.hpp"

namespace jeu {

// Place un planeur a partir de la position (ligne, colonne).
void Motif::placerPlaneur(Grille& grille, int ligne, int colonne) {
    const int forme[3][3] = {
        {0, 1, 0},
        {0, 0, 1},
        {1, 1, 1}
    };

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            // Verifie que la cellule cible appartient bien a la grille.
            if (ligne + i >= 0 && ligne + i < grille.lignes()
                && colonne + j >= 0 && colonne + j < grille.colonnes()
                && forme[i][j]) {
                grille.cellule(ligne + i, colonne + j)
                    .definirEtat(EtatVivant::obtenir());
            }
        }
    }
}

// Place trois cellules vivantes horizontalement : le clignotant.
void Motif::placerClignotant(Grille& grille, int ligne, int colonne) {
    for (int j = 0; j < 3 && colonne + j < grille.colonnes(); ++j) {
        if (ligne >= 0 && ligne < grille.lignes() && colonne + j >= 0) {
            grille.cellule(ligne, colonne + j)
                .definirEtat(EtatVivant::obtenir());
        }
    }
}

// Place un bloc de quatre cellules vivantes (motif stable).
void Motif::placerBloc(Grille& grille, int ligne, int colonne) {
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            if (ligne + i >= 0 && ligne + i < grille.lignes()
                && colonne + j >= 0 && colonne + j < grille.colonnes()) {
                grille.cellule(ligne + i, colonne + j)
                    .definirEtat(EtatVivant::obtenir());
            }
        }
    }
}

} // namespace jeu
