#include "jeu/Jeu.hpp"
namespace jeu {
Jeu::Jeu(const Grille& g) : depart_(g), grille_(g) {}
const Grille& Jeu::grille() const { return grille_; }
int Jeu::generation() const { return generation_; }
void Jeu::avancer(const Regle& r,bool p) { historique_.push_back(grille_); grille_=grille_.generationSuivante(r,p); ++generation_; }
bool Jeu::retourArriere() { if(historique_.empty()) return false; grille_=historique_.back(); historique_.pop_back(); --generation_; return true; }
void Jeu::reinitialiser() { grille_=depart_; historique_.clear(); generation_=0; }
bool Jeu::estStable(const Regle& r,bool p) const { return grille_.identique(grille_.generationSuivante(r,p)); }
}
