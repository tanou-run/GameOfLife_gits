#pragma once

namespace jeu {

// Les regles sont separees des etats : on peut en ajouter sans modifier la grille.
class Regle {
public:
    virtual ~Regle() = default;
    virtual bool naissance(int voisinsVivants) const = 0;
    virtual bool survie(int voisinsVivants) const = 0;
    virtual const char* nom() const = 0;
};

class RegleConway final : public Regle {
public:
    bool naissance(int n) const override { return n == 3; }
    bool survie(int n) const override { return n == 2 || n == 3; }
    const char* nom() const override { return "Conway"; }
};

class RegleHighLife final : public Regle {
public:
    bool naissance(int n) const override { return n == 3 || n == 6; }
    bool survie(int n) const override { return n == 2 || n == 3; }
    const char* nom() const override { return "HighLife"; }
};

} // namespace jeu
