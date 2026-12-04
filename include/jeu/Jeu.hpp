#pragma once

#include <vector>

#include "jeu/Grille.hpp"

namespace jeu {

// Pilote la simulation : generations, historique et detection de stabilite.
class Jeu {
public:
    explicit Jeu(const Grille& grille);

    const Grille& grille() const;
    int generation() const;

    // Fait avancer la simulation d'une generation.
    void avancer(const Regle& regle, bool parallele = false);

    // Revient a l'etat precedent ou remet la simulation a son etat initial.
    bool retourArriere();
    void reinitialiser();

    // Indique si une generation supplementaire ne modifierait plus la grille.
    bool estStable(const Regle& regle, bool parallele = false) const;

private:
    Grille depart_;
    Grille grille_;
    std::vector<Grille> historique_;
    int generation_ = 0;
};

} // namespace jeu
