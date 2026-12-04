#include "jeu/EntreesSorties.hpp"
#include "jeu/EtatCellule.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>

namespace jeu {

// Lit un fichier texte et reconstruit la grille a partir de ses dimensions
// et des symboles qui representent l'etat de chaque cellule.
Grille EntreesSorties::lireGrille(const std::string& chemin) {
    std::ifstream fichier(chemin);

    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir : " + chemin);
    }

    int lignes;
    int colonnes;

    // Les deux premieres valeurs du fichier indiquent les dimensions.
    if (!(fichier >> lignes >> colonnes) || lignes <= 0 || colonnes <= 0) {
        throw std::runtime_error("Dimensions de grille invalides.");
    }

    Grille grille(lignes, colonnes);

    // Lecture des cellules ligne par ligne.
    for (int i = 0; i < lignes; ++i) {
        for (int j = 0; j < colonnes; ++j) {
            char symbole;

            if (!(fichier >> symbole)) {
                throw std::runtime_error(
                    "Le fichier ne contient pas assez de cellules."
                );
            }

            // Convertit le symbole 0, 1, 2 ou 3 en etat de cellule.
            auto etat = etatDepuisSymbole(symbole);

            if (!etat) {
                throw std::runtime_error(
                    "Symbole invalide : " + std::string(1, symbole)
                );
            }

            grille.cellule(i, j).definirEtat(*etat);
        }
    }

    return grille;
}

// Enregistre les dimensions puis le symbole de chaque cellule dans un fichier.
void EntreesSorties::enregistrerGrille(
    const Grille& grille,
    const std::string& chemin
) {
    std::ofstream fichier(chemin);

    if (!fichier) {
        throw std::runtime_error("Impossible de creer : " + chemin);
    }

    fichier << grille.lignes() << ' ' << grille.colonnes() << '\n';

    for (int i = 0; i < grille.lignes(); ++i) {
        for (int j = 0; j < grille.colonnes(); ++j) {
            if (j != 0) {
                fichier << ' ';
            }

            fichier << grille.cellule(i, j).etat().symbole();
        }

        fichier << '\n';
    }
}

// Affiche une representation lisible de la grille dans le terminal.
void EntreesSorties::afficherGrille(const Grille& grille) {
    for (int i = 0; i < grille.lignes(); ++i) {
        for (int j = 0; j < grille.colonnes(); ++j) {
            char symbole = grille.cellule(i, j).etat().symbole();

            // O : cellule vivante ; X : obstacle mort ; . : cellule morte.
            std::cout
                << (symbole == '1' || symbole == '3'
                        ? 'O'
                        : symbole == '2' ? 'X' : '.')
                << ' ';
        }

        std::cout << '\n';
    }
}

} // namespace jeu
