#include "jeu/VueGrille.hpp"
#include <algorithm>

namespace jeu {
void VueGrille::dessiner(sf::RenderWindow& fenetre, const Grille& grille,
                         const sf::FloatRect& zone) const {
    if (grille.lignes() <= 0 || grille.colonnes() <= 0) return;

    const float largeur = zone.size.x / static_cast<float>(grille.colonnes());
    const float hauteur = zone.size.y / static_cast<float>(grille.lignes());
    sf::RectangleShape cellule;
    cellule.setSize({std::max(1.f, largeur - 1.f), std::max(1.f, hauteur - 1.f)});

    for (int ligne = 0; ligne < grille.lignes(); ++ligne) {
        for (int colonne = 0; colonne < grille.colonnes(); ++colonne) {
            const auto& objet = grille.cellule(ligne, colonne);
            const char symbole = objet.etat().symbole();
            if (symbole == '1') cellule.setFillColor(sf::Color(72, 190, 130));
            else if (symbole == '2') cellule.setFillColor(sf::Color(115, 120, 135));
            else if (symbole == '3') cellule.setFillColor(sf::Color(235, 170, 65));
            else cellule.setFillColor(sf::Color(35, 42, 55));
            cellule.setPosition({zone.position.x + colonne * largeur,
                                 zone.position.y + ligne * hauteur});
            fenetre.draw(cellule);
        }
    }

    sf::RectangleShape contour;
    contour.setPosition(zone.position);
    contour.setSize(zone.size);
    contour.setFillColor(sf::Color::Transparent);
    contour.setOutlineThickness(1.f);
    contour.setOutlineColor(sf::Color(90, 100, 115));
    fenetre.draw(contour);
}
}
