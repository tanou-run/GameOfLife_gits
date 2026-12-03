#include "jeu/EtatCellule.hpp"
#include "jeu/Regle.hpp"
namespace jeu {
const EtatMort& EtatMort::obtenir() { static EtatMort etat; return etat; }
const EtatVivant& EtatVivant::obtenir() { static EtatVivant etat; return etat; }
const EtatObstacle& EtatObstacle::mort() { static EtatObstacle etat(false); return etat; }
const EtatObstacle& EtatObstacle::vivant() { static EtatObstacle etat(true); return etat; }
bool EtatMort::estVivante() const { return false; }
char EtatMort::symbole() const { return '0'; }
const EtatCellule& EtatMort::evoluer(const Regle& r, int n) const { return r.naissance(n) ? static_cast<const EtatCellule&>(EtatVivant::obtenir()) : *this; }
const EtatCellule& EtatMort::avecVie() const { return EtatVivant::obtenir(); }
bool EtatVivant::estVivante() const { return true; }
char EtatVivant::symbole() const { return '1'; }
const EtatCellule& EtatVivant::evoluer(const Regle& r, int n) const { return r.survie(n) ? *this : static_cast<const EtatCellule&>(EtatMort::obtenir()); }
const EtatCellule& EtatVivant::avecVie() const { return *this; }
bool EtatObstacle::estVivante() const { return vivant_; }
bool EtatObstacle::estObstacle() const { return true; }
char EtatObstacle::symbole() const { return vivant_ ? '3' : '2'; }
const EtatCellule& EtatObstacle::evoluer(const Regle&, int) const { return *this; }
const EtatCellule& EtatObstacle::avecVie() const { return *this; }
const EtatCellule* etatDepuisSymbole(char c) {
    switch (c) { case '0': return &EtatMort::obtenir(); case '1': return &EtatVivant::obtenir(); case '2': return &EtatObstacle::mort(); case '3': return &EtatObstacle::vivant(); default: return nullptr; }
}
}
