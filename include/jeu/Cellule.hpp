#pragma once

#include "jeu/EtatCellule.hpp"

namespace jeu {

// Une cellule contient une reference vers son etat courant.
class Cellule {
public:
    Cellule();
    explicit Cellule(const EtatCellule& etat);

    const EtatCellule& etat() const;
    void definirEtat(const EtatCellule& etat);

    bool estVivante() const;
    bool estObstacle() const;

private:
    const EtatCellule* etat_;
};

} // namespace jeu
