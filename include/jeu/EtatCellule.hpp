#pragma once

namespace jeu {

class Regle;

// Classe abstraite : chaque type de cellule definit son comportement.
class EtatCellule {
public:
    virtual ~EtatCellule() = default;
    virtual bool estVivante() const = 0;
    virtual bool estObstacle() const { return false; }
    virtual char symbole() const = 0;
    virtual const EtatCellule& evoluer(const Regle& regle, int voisinsVivants) const = 0;
    virtual const EtatCellule& avecVie() const = 0;
};

class EtatMort final : public EtatCellule {
public:
    static const EtatMort& obtenir();
    bool estVivante() const override;
    char symbole() const override;
    const EtatCellule& evoluer(const Regle& regle, int voisinsVivants) const override;
    const EtatCellule& avecVie() const override;
private:
    EtatMort() = default;
};

class EtatVivant final : public EtatCellule {
public:
    static const EtatVivant& obtenir();
    bool estVivante() const override;
    char symbole() const override;
    const EtatCellule& evoluer(const Regle& regle, int voisinsVivants) const override;
    const EtatCellule& avecVie() const override;
private:
    EtatVivant() = default;
};

class EtatObstacle final : public EtatCellule {
public:
    static const EtatObstacle& mort();
    static const EtatObstacle& vivant();
    bool estVivante() const override;
    bool estObstacle() const override;
    char symbole() const override;
    const EtatCellule& evoluer(const Regle&, int) const override;
    const EtatCellule& avecVie() const override;
private:
    explicit EtatObstacle(bool vivant) : vivant_(vivant) {}
    bool vivant_;
};

const EtatCellule* etatDepuisSymbole(char symbole);

} // namespace jeu
