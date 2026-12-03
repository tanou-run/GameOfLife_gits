#include "jeu/Grille.hpp"
#include <algorithm>
#include <stdexcept>
#include <thread>
namespace jeu {
Grille::Grille(int l, int c, Topologie t) : lignes_(l), colonnes_(c), topologie_(t), cellules_(static_cast<std::size_t>(l*c)) {
    if (l <= 0 || c <= 0) throw std::invalid_argument("La grille doit avoir des dimensions positives.");
}
int Grille::lignes() const { return lignes_; }
int Grille::colonnes() const { return colonnes_; }
Topologie Grille::topologie() const { return topologie_; }
void Grille::definirTopologie(Topologie t) { topologie_ = t; }
std::size_t Grille::indice(int l, int c) const { if(l<0||l>=lignes_||c<0||c>=colonnes_) throw std::out_of_range("Coordonnees hors de la grille."); return static_cast<std::size_t>(l*colonnes_+c); }
const Cellule& Grille::cellule(int l,int c) const { return cellules_[indice(l,c)]; }
Cellule& Grille::cellule(int l,int c) { return cellules_[indice(l,c)]; }
int Grille::compterVoisinsVivants(int l,int c) const {
    int total=0;
    for(int dl=-1;dl<=1;++dl) for(int dc=-1;dc<=1;++dc) {
        if(dl==0&&dc==0) continue;
        int nl=l+dl, nc=c+dc;
        if(topologie_==Topologie::Torique) { nl=(nl+lignes_)%lignes_; nc=(nc+colonnes_)%colonnes_; }
        else if(nl<0||nl>=lignes_||nc<0||nc>=colonnes_) continue;
        if(cellule(nl,nc).estVivante()) ++total;
    }
    return total;
}
Grille Grille::generationSuivante(const Regle& regle, bool parallele) const {
    Grille resultat(lignes_,colonnes_,topologie_);
    auto calculer=[&](int debut,int fin) { for(int i=debut;i<fin;++i) { int l=i/colonnes_, c=i%colonnes_; const Cellule& actuelle=cellules_[static_cast<std::size_t>(i)]; int voisins=compterVoisinsVivants(l,c); resultat.cellules_[static_cast<std::size_t>(i)].definirEtat(actuelle.etat().evoluer(regle,voisins)); } };
    int total=lignes_*colonnes_;
    if(!parallele || total<256) calculer(0,total);
    else { unsigned nb=std::max(2u,std::thread::hardware_concurrency()); nb=std::min(nb,static_cast<unsigned>(lignes_)); std::vector<std::thread> fils; int pas=(lignes_+static_cast<int>(nb)-1)/static_cast<int>(nb); for(unsigned i=0;i<nb;++i) { int debut=static_cast<int>(i)*pas*colonnes_; int fin=std::min(total,(static_cast<int>(i)+1)*pas*colonnes_); if(debut<fin) fils.emplace_back(calculer,debut,fin); } for(auto& fil:fils) fil.join(); }
    return resultat;
}
bool Grille::identique(const Grille& a) const { if(lignes_!=a.lignes_||colonnes_!=a.colonnes_||topologie_!=a.topologie_) return false; for(std::size_t i=0;i<cellules_.size();++i) if(cellules_[i].etat().symbole()!=a.cellules_[i].etat().symbole()) return false; return true; }
std::size_t Grille::nombreVivantes() const { return static_cast<std::size_t>(std::count_if(cellules_.begin(),cellules_.end(),[](const Cellule& c){return c.estVivante();})); }
}
