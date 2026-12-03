#pragma once
#include <SFML/Graphics.hpp>
#include "jeu/Grille.hpp"

namespace jeu {
class VueGrille {
public:
    void dessiner(sf::RenderWindow& fenetre, const Grille& grille,
                  const sf::FloatRect& zone) const;
};
}
