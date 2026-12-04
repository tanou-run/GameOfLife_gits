#pragma once

namespace jeu {

// Definit la maniere dont les bords de la grille sont traites.
enum class Topologie {
    Classique, // Les positions hors grille ne possedent pas de voisins.
    Torique    // Les bords opposes sont relies entre eux.
};

} // namespace jeu
