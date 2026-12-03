#pragma once
#include <cstddef>
#include <vector>
#include "jeu/Cellule.hpp"
#include "jeu/Topologie.hpp"
#include "jeu/Regle.hpp"

namespace jeu {

class Grille {
public:
    Grille(int lignes, int colonnes, Topologie topologie = Topologie::Classique);
    int lignes() const;
    int colonnes() const;
    Topologie topologie() const;
    void definirTopologie(Topologie topologie);
    const Cellule& cellule(int ligne, int colonne) const;
    Cellule& cellule(int ligne, int colonne);
    int compterVoisinsVivants(int ligne, int colonne) const;
    Grille generationSuivante(const Regle& regle, bool parallele = false) const;
    bool identique(const Grille& autre) const;
    std::size_t nombreVivantes() const;
private:
    int lignes_;
    int colonnes_;
    Topologie topologie_;
    std::vector<Cellule> cellules_;
    std::size_t indice(int ligne, int colonne) const;
};

} // namespace jeu
