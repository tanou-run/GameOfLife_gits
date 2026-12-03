#include "jeu/Motif.hpp"
namespace jeu {
void Motif::placerPlaneur(Grille& g,int l,int c) { const int forme[3][3]={{0,1,0},{0,0,1},{1,1,1}}; for(int i=0;i<3;++i) for(int j=0;j<3;++j) if(l+i>=0&&l+i<g.lignes()&&c+j>=0&&c+j<g.colonnes()&&forme[i][j]) g.cellule(l+i,c+j).definirEtat(EtatVivant::obtenir()); }
void Motif::placerClignotant(Grille& g,int l,int c) { for(int j=0;j<3&&c+j<g.colonnes();++j) if(l>=0&&l<g.lignes()&&c+j>=0) g.cellule(l,c+j).definirEtat(EtatVivant::obtenir()); }
void Motif::placerBloc(Grille& g,int l,int c) { for(int i=0;i<2;++i) for(int j=0;j<2;++j) if(l+i>=0&&l+i<g.lignes()&&c+j>=0&&c+j<g.colonnes()) g.cellule(l+i,c+j).definirEtat(EtatVivant::obtenir()); }
}
