# Guide de compréhension et de soutenance

## Présentation

Le programme simule l'évolution d'une population de cellules sur une grille à deux dimensions. Une cellule est morte ou vivante. Des cellules obstacles peuvent aussi être placées ; elles ne changent jamais d'état.

## Règles

### Conway
- Une cellule morte devient vivante si elle possède exactement 3 voisines vivantes.
- Une cellule vivante reste vivante avec 2 ou 3 voisines vivantes.
- Dans les autres cas, elle meurt.

### HighLife
HighLife reprend les règles de survie de Conway et ajoute une naissance avec 6 voisines vivantes.

## Organisation orientée objet

- `Cellule` contient une référence vers son état.
- `EtatCellule` est une classe abstraite. `EtatMort`, `EtatVivant` et `EtatObstacle` en héritent.
- `Regle` est une autre classe abstraite. `RegleConway` et `RegleHighLife` implémentent leurs propres comportements.
- `Grille` contient les cellules et calcule les voisines.
- `Jeu` gère les générations, la grille initiale et l'historique.
- `Motif` place les formes prédéfinies.
- `EntreesSorties` lit et écrit les fichiers.
- `VueGrille` dessine la grille et `ModeGraphique` gère la fenêtre et les interactions SFML.

## Concepts de POO

- **Encapsulation** : les attributs des classes du modèle sont privés.
- **Abstraction** : `EtatCellule` et `Regle` définissent des comportements communs.
- **Héritage** : les états concrets et les règles concrètes héritent de leurs classes abstraites.
- **Polymorphisme** : le programme appelle `evoluer()` sur un état et les méthodes de règle via une référence de classe de base.
- **Responsabilité unique** : le moteur, les fichiers, les motifs et l'affichage sont séparés.

## Extensions demandées

- **Grille torique** : les coordonnées dépassant un bord reviennent de l'autre côté.
- **Obstacles** : les symboles `2` et `3` représentent les obstacles morts et vivants.
- **Motifs** : planeur, clignotant et bloc.
- **Parallélisme** : la grille peut calculer plusieurs lignes en parallèle avec `std::thread`.
- **Historique** : `Jeu` conserve les grilles précédentes pour permettre un retour en arrière.

## Vérifications

Compiler puis lancer :

```bash
cmake -S . -B build
cmake --build build -j
ctest --test-dir build --output-on-failure
./build/jeu_de_la_vie --tests
```

