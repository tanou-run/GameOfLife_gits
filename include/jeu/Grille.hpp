#pragma once

#include <cstddef>
#include <vector>

#include "jeu/Cellule.hpp"
#include "jeu/Topologie.hpp"
#include "jeu/Regle.hpp"

namespace jeu {

// Represente la grille et gere le voisinage ainsi que le calcul d'une generation.
class Grille {
public:
    Grille(
        int lignes,
        int colonnes,
        Topologie topologie = Topologie::Classique
    );

    int lignes() const;
    int colonnes() const;

    Topologie topologie() const;
    void definirTopologie(Topologie topologie);

    // Acces a une cellule par ses coordonnees.
    const Cellule& cellule(int ligne, int colonne) const;
    Cellule& cellule(int ligne, int colonne);

    // Compte les voisins vivants et calcule une nouvelle grille.
    int compterVoisinsVivants(int ligne, int colonne) const;
    Grille generationSuivante(
        const Regle& regle,
        bool parallele = false
    ) const;

    // Fonctions utiles pour les comparaisons et les statistiques.
    bool identique(const Grille& autre) const;
    std::size_t nombreVivantes() const;

private:
    int lignes_;
    int colonnes_;
    Topologie topologie_;
    std::vector<Cellule> cellules_;

    // Convertit les coordonnees en position dans le tableau de cellules.
    std::size_t indice(int ligne, int colonne) const;
};

} // namespace jeu
