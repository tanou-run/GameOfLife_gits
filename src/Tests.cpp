#include "jeu/Tests.hpp"
#include "jeu/Grille.hpp"
#include "jeu/Jeu.hpp"
#include "jeu/Motif.hpp"

#include <iostream>

namespace jeu {

// Execute les tests automatiques des principales fonctionnalites du projet.
int lancerTests() {
    int reussis = 0;
    int total = 0;

    // Centralise l'affichage du resultat de chaque verification.
    auto verifier = [&](bool ok, const char* nom) {
        ++total;

        if (ok) {
            ++reussis;
            std::cout << "[OK] " << nom << '\n';
        } else {
            std::cout << "[ECHEC] " << nom << '\n';
        }
    };

    RegleConway conway;
    RegleHighLife highlife;

    // Test du motif clignotant et de son evolution sur deux generations.
    Grille grille(5, 5);
    Motif::placerClignotant(grille, 2, 1);

    verifier(
        grille.nombreVivantes() == 3,
        "Creation d'un clignotant"
    );

    Grille generation1 = grille.generationSuivante(conway);

    verifier(
        generation1.nombreVivantes() == 3,
        "Le clignotant conserve trois cellules vivantes"
    );

    verifier(
        generation1.cellule(1, 2).estVivante()
            && generation1.cellule(2, 2).estVivante()
            && generation1.cellule(3, 2).estVivante(),
        "Le clignotant change d'orientation"
    );

    Grille generation2 = generation1.generationSuivante(conway);

    verifier(
        generation2.identique(grille),
        "Le clignotant revient a son etat initial"
    );

    // Verifie la difference entre les regles de Conway et HighLife.
    Grille highlifeTest(5, 5);
    highlifeTest.cellule(2, 1).definirEtat(EtatMort::obtenir());

    verifier(
        conway.naissance(3)
            && !conway.naissance(6)
            && highlife.naissance(6),
        "Regles Conway et HighLife"
    );

    // Un obstacle vivant doit conserver son etat apres une generation.
    Grille obstacle(3, 3);
    obstacle.cellule(1, 1).definirEtat(EtatObstacle::vivant());

    verifier(
        obstacle.generationSuivante(conway)
            .cellule(1, 1).etat().symbole() == '3',
        "Un obstacle ne change pas"
    );

    // Verifie le raccordement des voisins sur les bords d'une grille torique.
    Grille torique(3, 3, Topologie::Torique);
    torique.cellule(0, 0).definirEtat(EtatVivant::obtenir());

    verifier(
        torique.compterVoisinsVivants(2, 2) == 1,
        "Voisinage torique aux bords"
    );

    // Verifie l'avance d'une generation et le retour a l'etat precedent.
    Jeu jeuTest(grille);
    jeuTest.avancer(conway);

    verifier(
        jeuTest.generation() == 1,
        "Avancer une generation"
    );

    verifier(
        jeuTest.retourArriere() && jeuTest.grille().identique(grille),
        "Retour a la generation precedente"
    );

    // Compare les resultats du calcul sequentiel et du calcul parallele.
    Grille sequentielle(20, 20);
    Grille parallele(20, 20);

    Motif::placerPlaneur(sequentielle, 5, 5);
    parallele = sequentielle;

    verifier(
        sequentielle.generationSuivante(conway).identique(
            sequentielle.generationSuivante(conway, true)
        ),
        "Calcul sequentiel et parallele identiques"
    );

    std::cout << "\nResultat : " << reussis << " / "
              << total << " tests reussis.\n";

    return reussis == total ? 0 : 1;
}

} // namespace jeu
