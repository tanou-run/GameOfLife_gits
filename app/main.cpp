#include "jeu/Menu.hpp"
#include "jeu/Tests.hpp"
#include "jeu/EntreesSorties.hpp"
#include "jeu/Jeu.hpp"
#ifdef JEU_AVEC_SFML
#include "jeu/ModeGraphique.hpp"
#endif
#include <filesystem>
#include <iostream>
#include <limits>
#include <string>

int main(int argc, char* argv[]) {
    try {
        if (argc == 1) {
            int choix = -1;
            while (choix != 0) {
                std::cout << "\n========== JEU DE LA VIE ==========\n\n"
                          << "Choisissez votre mode :\n\n"
                          << "[1] Mode console\n"
                          << "    Jouer dans le terminal avec des commandes clavier.\n\n"
                          << "[2] Mode graphique\n"
                          << "    Jouer avec une interface visuelle SFML.\n\n"
                          << "[0] Quitter\n\n"
                          << "Votre choix : ";
                if (!(std::cin >> choix)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    choix = -1;
                    std::cout << "Saisie invalide : entrez 0, 1 ou 2.\n";
                    continue;
                }
                if (choix == 1) {
                    jeu::lancerMenu();
                    choix = -1;
                } else if (choix == 2) {
#ifdef JEU_AVEC_SFML
                    jeu::lancerModeGraphique();
#else
                    std::cout << "Le mode graphique n'est pas disponible : SFML 3 n'a pas ete detectee a la compilation.\n";
                    std::cout << "Installez SFML 3 puis recompilez le projet.\n";
#endif
                    choix = -1;
                } else if (choix != 0) {
                    std::cout << "Choix invalide. Entrez 0, 1 ou 2.\n";
                    choix = -1;
                }
            }
            std::cout << "Au revoir !\n";
            return 0;
        }

        const std::string commande = argv[1];
        if (commande == "--menu") {
            jeu::lancerMenu();
            return 0;
        }
        if (commande == "--tests") return jeu::lancerTests();

        if (commande == "--console" && argc >= 3) {
            jeu::Grille grille = jeu::EntreesSorties::lireGrille(argv[2]);
            jeu::Jeu partie(grille);
            jeu::RegleConway regle;
            const int maximum = argc >= 4 ? std::stoi(argv[3]) : 100;
            const std::filesystem::path entree(argv[2]);
            const std::string dossier = entree.stem().string() + "_out";
            std::filesystem::create_directories(dossier);

            for (int i = 1; i <= maximum; ++i) {
                partie.avancer(regle);
                std::string numero = std::to_string(i);
                while (numero.size() < 4) numero = "0" + numero;
                jeu::EntreesSorties::enregistrerGrille(
                    partie.grille(), dossier + "/iteration_" + numero + ".txt");
                if (partie.estStable(regle)) break;
            }
            std::cout << "Resultats enregistres dans " << dossier << "\n";
            return 0;
        }

        std::cout << "Utilisation : ./jeu_de_la_vie [--menu | --tests | --console fichier [iterations]]\n";
        return 0;
    } catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << '\n';
        return 1;
    }
}
