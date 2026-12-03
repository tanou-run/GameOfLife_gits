#pragma once
#include <vector>
#include "jeu/Grille.hpp"
namespace jeu {
class Jeu {
public:
    explicit Jeu(const Grille& grille);
    const Grille& grille() const;
    int generation() const;
    void avancer(const Regle& regle, bool parallele = false);
    bool retourArriere();
    void reinitialiser();
    bool estStable(const Regle& regle, bool parallele = false) const;
private:
    Grille depart_;
    Grille grille_;
    std::vector<Grille> historique_;
    int generation_ = 0;
};
}
