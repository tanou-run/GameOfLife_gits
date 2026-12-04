#include "jeu/Grille.hpp"

#include <algorithm>
#include <stdexcept>
#include <thread>

namespace jeu {

// Construit une grille contenant lignes x colonnes cellules.
Grille::Grille(int lignes, int colonnes, Topologie topologie)
    : lignes_(lignes),
      colonnes_(colonnes),
      topologie_(topologie),
      cellules_(static_cast<std::size_t>(lignes * colonnes)) {
    if (lignes <= 0 || colonnes <= 0) {
        throw std::invalid_argument(
            "La grille doit avoir des dimensions positives."
        );
    }
}

int Grille::lignes() const {
    return lignes_;
}

int Grille::colonnes() const {
    return colonnes_;
}

Topologie Grille::topologie() const {
    return topologie_;
}

// Permet de choisir entre une grille classique et une grille torique.
void Grille::definirTopologie(Topologie topologie) {
    topologie_ = topologie;
}

// Transforme les coordonnees (ligne, colonne) en indice du tableau interne.
std::size_t Grille::indice(int ligne, int colonne) const {
    if (ligne < 0 || ligne >= lignes_
        || colonne < 0 || colonne >= colonnes_) {
        throw std::out_of_range("Coordonnees hors de la grille.");
    }

    return static_cast<std::size_t>(ligne * colonnes_ + colonne);
}

const Cellule& Grille::cellule(int ligne, int colonne) const {
    return cellules_[indice(ligne, colonne)];
}

Cellule& Grille::cellule(int ligne, int colonne) {
    return cellules_[indice(ligne, colonne)];
}

// Compte les huit cellules voisines, en tenant compte de la topologie.
int Grille::compterVoisinsVivants(int ligne, int colonne) const {
    int total = 0;

    for (int decalageLigne = -1; decalageLigne <= 1; ++decalageLigne) {
        for (int decalageColonne = -1;
             decalageColonne <= 1;
             ++decalageColonne) {
            // La cellule centrale ne fait pas partie de ses voisines.
            if (decalageLigne == 0 && decalageColonne == 0) {
                continue;
            }

            int nouvelleLigne = ligne + decalageLigne;
            int nouvelleColonne = colonne + decalageColonne;

            if (topologie_ == Topologie::Torique) {
                // Sur un tore, depasser un bord fait reapparaitre de l'autre cote.
                nouvelleLigne = (nouvelleLigne + lignes_) % lignes_;
                nouvelleColonne = (nouvelleColonne + colonnes_) % colonnes_;
            } else if (nouvelleLigne < 0 || nouvelleLigne >= lignes_
                       || nouvelleColonne < 0
                       || nouvelleColonne >= colonnes_) {
                // En topologie classique, les positions hors grille sont ignorees.
                continue;
            }

            if (cellule(nouvelleLigne, nouvelleColonne).estVivante()) {
                ++total;
            }
        }
    }

    return total;
}

// Calcule une nouvelle grille sans modifier la grille courante.
Grille Grille::generationSuivante(
    const Regle& regle,
    bool parallele
) const {
    Grille resultat(lignes_, colonnes_, topologie_);

    // Calcule les cellules d'un intervalle d'indices du tableau.
    auto calculer = [&](int debut, int fin) {
        for (int i = debut; i < fin; ++i) {
            int ligne = i / colonnes_;
            int colonne = i % colonnes_;

            const Cellule& actuelle = cellules_[static_cast<std::size_t>(i)];
            int voisins = compterVoisinsVivants(ligne, colonne);

            resultat.cellules_[static_cast<std::size_t>(i)]
                .definirEtat(actuelle.etat().evoluer(regle, voisins));
        }
    };

    int total = lignes_ * colonnes_;

    // Les petites grilles sont calculees sequentiellement.
    if (!parallele || total < 256) {
        calculer(0, total);
    } else {
        // Pour les grandes grilles, repartit les lignes entre plusieurs threads.
        unsigned nombreFils = std::max(2u, std::thread::hardware_concurrency());
        nombreFils = std::min(nombreFils, static_cast<unsigned>(lignes_));

        std::vector<std::thread> fils;
        int pas = (lignes_ + static_cast<int>(nombreFils) - 1)
                  / static_cast<int>(nombreFils);

        for (unsigned i = 0; i < nombreFils; ++i) {
            int debut = static_cast<int>(i) * pas * colonnes_;
            int fin = std::min(
                total,
                (static_cast<int>(i) + 1) * pas * colonnes_
            );

            if (debut < fin) {
                fils.emplace_back(calculer, debut, fin);
            }
        }

        // Attend la fin de tous les calculs avant de retourner le resultat.
        for (auto& fil : fils) {
            fil.join();
        }
    }

    return resultat;
}

// Compare les dimensions, la topologie et l'etat de toutes les cellules.
bool Grille::identique(const Grille& autre) const {
    if (lignes_ != autre.lignes_
        || colonnes_ != autre.colonnes_
        || topologie_ != autre.topologie_) {
        return false;
    }

    for (std::size_t i = 0; i < cellules_.size(); ++i) {
        if (cellules_[i].etat().symbole()
            != autre.cellules_[i].etat().symbole()) {
            return false;
        }
    }

    return true;
}

// Compte toutes les cellules considerees comme vivantes.
std::size_t Grille::nombreVivantes() const {
    return static_cast<std::size_t>(
        std::count_if(
            cellules_.begin(),
            cellules_.end(),
            [](const Cellule& cellule) {
                return cellule.estVivante();
            }
        )
    );
}

} // namespace jeu
