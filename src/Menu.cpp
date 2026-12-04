#include "jeu/Menu.hpp"
#include "jeu/EntreesSorties.hpp"
#include "jeu/Jeu.hpp"
#include "jeu/Motif.hpp"
#include "jeu/Tests.hpp"

#include <chrono>
#include <filesystem>
#include <iostream>
#include <limits>
#include <string>
#include <thread>

namespace jeu {

// Lance une simulation en mode terminal a partir d'un fichier de grille.
static void lancerSimulation() {
    std::string chemin;
    std::cout << "Chemin du fichier de grille : ";
    std::cin >> chemin;

    try {
        Grille grille = EntreesSorties::lireGrille(chemin);
        RegleConway conway;
        RegleHighLife highlife;

        int choixRegle = 1;
        int maximum = 100;
        char topologie = 'n';
        char parallele = 'n';

        std::cout << "Regle : 1-Conway, 2-HighLife : ";
        std::cin >> choixRegle;

        std::cout << "Grille torique ? (o/n) : ";
        std::cin >> topologie;

        if (topologie == 'o' || topologie == 'O') {
            grille.definirTopologie(Topologie::Torique);
        }

        Jeu partie(grille);

        std::cout << "Calcul parallele ? (o/n) : ";
        std::cin >> parallele;

        // L'utilisateur choisit ici le nombre maximal de generations.
        std::cout << "Nombre maximum de generations : ";
        std::cin >> maximum;

        const Regle& regle =
            choixRegle == 2
                ? static_cast<const Regle&>(highlife)
                : static_cast<const Regle&>(conway);

        // Cree un dossier de sortie a partir du nom du fichier d'entree.
        std::filesystem::path entree(chemin);
        std::string dossier = entree.stem().string() + "_out";
        std::filesystem::create_directories(dossier);

        // Execute au maximum le nombre de generations demande.
        for (int i = 1; i <= maximum; ++i) {
            partie.avancer(regle, parallele == 'o' || parallele == 'O');

            std::string nom =
                dossier + "/iteration_"
                + (i < 10 ? "000" : i < 100 ? "00" : "0")
                + std::to_string(i) + ".txt";

            EntreesSorties::enregistrerGrille(partie.grille(), nom);

            std::cout << "\nGeneration " << partie.generation()
                      << " (" << partie.grille().nombreVivantes()
                      << " vivantes)\n";

            EntreesSorties::afficherGrille(partie.grille());

            // Une grille stable n'evolue plus : la simulation peut s'arreter.
            if (partie.estStable(regle)) {
                std::cout << "La grille est stable. Fin de la simulation.\n";
                break;
            }
        }

        std::cout << "Resultats enregistres dans : " << dossier << "\n";
    } catch (const std::exception& erreur) {
        std::cout << "Erreur : " << erreur.what() << '\n';
    }
}

// Affiche le menu principal et traite le choix de l'utilisateur.
void lancerMenu() {
    bool continuer = true;

    while (continuer) {
        std::cout
            << "\n====================================\n"
            << "  JEU DE LA VIE - MENU PRINCIPAL\n"
            << "====================================\n"
            << "1. Lancer une simulation depuis un fichier\n"
            << "2. Creer une grille vide et ajouter un motif\n"
            << "3. Lancer les tests unitaires\n"
            << "4. Aide sur le format des fichiers\n"
            << "0. Quitter\n"
            << "Votre choix : ";

        int choix;
        if (!(std::cin >> choix)) {
            return;
        }

        if (choix == 1) {
            lancerSimulation();
        } else if (choix == 2) {
            int lignes;
            int colonnes;

            std::cout << "Nombre de lignes et colonnes : ";

            if (!(std::cin >> lignes >> colonnes)
                || lignes <= 0 || colonnes <= 0) {
                std::cin.clear();
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(),
                    '\n'
                );
                std::cout << "Dimensions invalides.\n";
                continue;
            }

            Grille grille(lignes, colonnes);
            int motif;

            std::cout
                << "Motif : 1-planeur, 2-clignotant, 3-bloc : ";
            std::cin >> motif;

            if (motif == 1) {
                Motif::placerPlaneur(grille, 0, 0);
            } else if (motif == 2) {
                Motif::placerClignotant(
                    grille,
                    lignes / 2,
                    colonnes / 2 - 1
                );
            } else {
                Motif::placerBloc(grille, lignes / 2, colonnes / 2);
            }

            EntreesSorties::afficherGrille(grille);

            std::string nom;
            std::cout
                << "Nom du fichier de depart (ex: data/ma_grille.txt) : ";
            std::cin >> nom;

            EntreesSorties::enregistrerGrille(grille, nom);
            std::cout << "Grille enregistree.\n";
        } else if (choix == 3) {
            lancerTests();
        } else if (choix == 4) {
            std::cout
                << "Format : premiere ligne = lignes colonnes, puis les "
                << "valeurs 0 (mort), 1 (vivante), 2 (obstacle mort), "
                << "3 (obstacle vivant).\n";
        } else if (choix == 0) {
            continuer = false;
        } else {
            std::cout << "Choix inconnu.\n";
        }
    }
}

} // namespace jeu
