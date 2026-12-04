#pragma once

namespace jeu {

class Regle;

// Interface commune aux differents etats possibles d'une cellule.
class EtatCellule {
public:
    virtual ~EtatCellule() = default;

    virtual bool estVivante() const = 0;
    virtual bool estObstacle() const {
        return false;
    }
    virtual char symbole() const = 0;

    // Calcule l'etat suivant en fonction de la regle et du nombre de voisins.
    virtual const EtatCellule& evoluer(
        const Regle& regle,
        int voisinsVivants
    ) const = 0;

    virtual const EtatCellule& avecVie() const = 0;
};

// Etat d'une cellule ordinaire morte.
class EtatMort final : public EtatCellule {
public:
    static const EtatMort& obtenir();

    bool estVivante() const override;
    char symbole() const override;
    const EtatCellule& evoluer(
        const Regle& regle,
        int voisinsVivants
    ) const override;
    const EtatCellule& avecVie() const override;

private:
    EtatMort() = default;
};

// Etat d'une cellule ordinaire vivante.
class EtatVivant final : public EtatCellule {
public:
    static const EtatVivant& obtenir();

    bool estVivante() const override;
    char symbole() const override;
    const EtatCellule& evoluer(
        const Regle& regle,
        int voisinsVivants
    ) const override;
    const EtatCellule& avecVie() const override;

private:
    EtatVivant() = default;
};

// Un obstacle peut etre mort ou vivant, mais son etat n'evolue pas.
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

// Convertit un symbole du fichier en etat correspondant.
const EtatCellule* etatDepuisSymbole(char symbole);

} // namespace jeu
