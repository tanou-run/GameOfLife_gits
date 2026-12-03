#include "jeu/EntreesSorties.hpp"
#include "jeu/EtatCellule.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>
namespace jeu {
Grille EntreesSorties::lireGrille(const std::string& chemin) { std::ifstream f(chemin); if(!f) throw std::runtime_error("Impossible d'ouvrir : "+chemin); int l,c; if(!(f>>l>>c)||l<=0||c<=0) throw std::runtime_error("Dimensions de grille invalides."); Grille g(l,c); for(int i=0;i<l;++i) for(int j=0;j<c;++j) { char s; if(!(f>>s)) throw std::runtime_error("Le fichier ne contient pas assez de cellules."); auto e=etatDepuisSymbole(s); if(!e) throw std::runtime_error("Symbole invalide : "+std::string(1,s)); g.cellule(i,j).definirEtat(*e); } return g; }
void EntreesSorties::enregistrerGrille(const Grille& g,const std::string& chemin) { std::ofstream f(chemin); if(!f) throw std::runtime_error("Impossible de creer : "+chemin); f<<g.lignes()<<' '<<g.colonnes()<<'\n'; for(int i=0;i<g.lignes();++i){for(int j=0;j<g.colonnes();++j){if(j)f<<' ';f<<g.cellule(i,j).etat().symbole();}f<<'\n';} }
void EntreesSorties::afficherGrille(const Grille& g) { for(int i=0;i<g.lignes();++i){for(int j=0;j<g.colonnes();++j){char s=g.cellule(i,j).etat().symbole(); std::cout<<(s=='1'||s=='3'?'O':s=='2'?'X':'.')<<' ';}std::cout<<'\n';} }
}
