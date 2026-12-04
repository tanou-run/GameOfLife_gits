#include "jeu/EtatCellule.hpp"
#include "jeu/Regle.hpp"

namespace jeu {

// Les instances des etats sont uniques et reutilisees dans tout le programme.
const EtatMort& EtatMort::obtenir() {
    static EtatMort etat;
    return etat;
}

const EtatVivant& EtatVivant::obtenir() {
    static EtatVivant etat;
    return etat;
}

const EtatObstacle& EtatObstacle::mort() {
    static EtatObstacle etat(false);
    return etat;
}

const EtatObstacle& EtatObstacle::vivant() {
    static EtatObstacle etat(true);
    return etat;
}

// Une cellule morte ne compte pas comme vivante.
bool EtatMort::estVivante() const {
    return false;
}

char EtatMort::symbole() const {
    return '0';
}

// Une cellule morte nait si la regle autorise ce nombre de voisins.
const EtatCellule& EtatMort::evoluer(const Regle& regle, int voisins) const {
    return regle.naissance(voisins)
        ? static_cast<const EtatCellule&>(EtatVivant::obtenir())
        : *this;
}

const EtatCellule& EtatMort::avecVie() const {
    return EtatVivant::obtenir();
}

// Une cellule vivante reste vivante si la regle autorise sa survie.
bool EtatVivant::estVivante() const {
    return true;
}

char EtatVivant::symbole() const {
    return '1';
}

const EtatCellule& EtatVivant::evoluer(
    const Regle& regle,
    int voisins
) const {
    return regle.survie(voisins)
        ? *this
        : static_cast<const EtatCellule&>(EtatMort::obtenir());
}

const EtatCellule& EtatVivant::avecVie() const {
    return *this;
}

// Un obstacle conserve toujours son etat, qu'il soit vivant ou mort.
bool EtatObstacle::estVivante() const {
    return vivant_;
}

bool EtatObstacle::estObstacle() const {
    return true;
}

char EtatObstacle::symbole() const {
    return vivant_ ? '3' : '2';
}

const EtatCellule& EtatObstacle::evoluer(const Regle&, int) const {
    return *this;
}

const EtatCellule& EtatObstacle::avecVie() const {
    return *this;
}

// Associe chaque symbole du fichier au type d'etat correspondant.
const EtatCellule* etatDepuisSymbole(char symbole) {
    switch (symbole) {
        case '0':
            return &EtatMort::obtenir();
        case '1':
            return &EtatVivant::obtenir();
        case '2':
            return &EtatObstacle::mort();
        case '3':
            return &EtatObstacle::vivant();
        default:
            return nullptr;
    }
}

} // namespace jeu
