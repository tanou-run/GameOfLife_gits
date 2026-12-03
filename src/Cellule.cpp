#include "jeu/Cellule.hpp"
namespace jeu {
Cellule::Cellule() : etat_(&EtatMort::obtenir()) {}
Cellule::Cellule(const EtatCellule& etat) : etat_(&etat) {}
const EtatCellule& Cellule::etat() const { return *etat_; }
void Cellule::definirEtat(const EtatCellule& etat) { etat_ = &etat; }
bool Cellule::estVivante() const { return etat_->estVivante(); }
bool Cellule::estObstacle() const { return etat_->estObstacle(); }
}
