#include "jeu/Tests.hpp"
#include "jeu/Grille.hpp"
#include "jeu/Jeu.hpp"
#include "jeu/Motif.hpp"
#include <iostream>
namespace jeu {
int lancerTests() {
    int reussis=0, total=0;
    auto verifier=[&](bool ok,const char* nom){++total;if(ok){++reussis;std::cout<<"[OK] "<<nom<<'\n';}else std::cout<<"[ECHEC] "<<nom<<'\n';};
    RegleConway conway; RegleHighLife highlife;
    Grille g(5,5); Motif::placerClignotant(g,2,1);
    verifier(g.nombreVivantes()==3,"Creation d'un clignotant");
    Grille g1=g.generationSuivante(conway);
    verifier(g1.nombreVivantes()==3,"Le clignotant conserve trois cellules vivantes");
    verifier(g1.cellule(1,2).estVivante() && g1.cellule(2,2).estVivante() && g1.cellule(3,2).estVivante(),"Le clignotant change d'orientation");
    Grille g2=g1.generationSuivante(conway);
    verifier(g2.identique(g),"Le clignotant revient a son etat initial");
    Grille h(5,5); h.cellule(2,1).definirEtat(EtatMort::obtenir());
    verifier(conway.naissance(3)&&!conway.naissance(6)&&highlife.naissance(6),"Regles Conway et HighLife");
    Grille obstacle(3,3); obstacle.cellule(1,1).definirEtat(EtatObstacle::vivant());
    verifier(obstacle.generationSuivante(conway).cellule(1,1).etat().symbole()=='3',"Un obstacle ne change pas");
    Grille torique(3,3,Topologie::Torique); torique.cellule(0,0).definirEtat(EtatVivant::obtenir());
    verifier(torique.compterVoisinsVivants(2,2)==1,"Voisinage torique aux bords");
    Jeu jeuTest(g); jeuTest.avancer(conway); verifier(jeuTest.generation()==1,"Avancer une generation"); verifier(jeuTest.retourArriere()&&jeuTest.grille().identique(g),"Retour a la generation precedente");
    Grille sequentielle(20,20), parallele(20,20); Motif::placerPlaneur(sequentielle,5,5); parallele=sequentielle;
    verifier(sequentielle.generationSuivante(conway).identique(sequentielle.generationSuivante(conway,true)),"Calcul sequentiel et parallele identiques");
    std::cout<<"\nResultat : "<<reussis<<" / "<<total<<" tests reussis.\n";
    return reussis==total?0:1;
}
}
