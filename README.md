# Jeu de la Vie — C++17 et SFML 3

Projet reconstruit à partir de l'énoncé. Le moteur du jeu est indépendant de l'interface graphique. Lorsque SFML 3 est installée, le lancement sans argument ouvre directement le menu graphique.

## 1. Prérequis

- CMake 3.16 ou plus récent
- Compilateur C++17 (GCC, Clang ou MSVC)
- Threads (fourni avec l'environnement C++)
- SFML 3 : modules Graphics, Window et System pour l'interface graphique

## 2. Compilation sous Linux / WSL

Depuis le dossier du projet :

```bash
cmake -S . -B build
cmake --build build -j
ctest --test-dir build --output-on-failure
```

Si SFML 3 est installée et détectée par CMake, la fenêtre graphique est compilée automatiquement. Sinon, le programme reste utilisable avec le menu console.

## 3. Lancement

```bash
./build/jeu_de_la_vie
```

Le programme affiche d'abord le menu de choix : `[1] Mode console`, `[2] Mode graphique`, `[0] Quitter`. Le mode graphique nécessite SFML 3.

Pour forcer le menu console :

```bash
./build/jeu_de_la_vie --menu
```

Pour lancer les tests :

```bash
./build/jeu_de_la_vie --tests
```

Pour exécuter le mode automatique demandé dans l'énoncé :

```bash
./build/jeu_de_la_vie --console data/blinker.txt 100
```

Les générations sont enregistrées dans un dossier portant le nom du fichier d'entrée suivi de `_out`.

## 4. Utilisation de l'interface graphique

- **Charger blinker / planeur** : charge un exemple fourni.
- **Nouvelle grille vide** : crée une grille de 25 lignes et 35 colonnes.
- **Charger un fichier** : demande le chemin dans le terminal depuis lequel le programme a été lancé.
- **Démarrer / Pause** : démarre ou arrête l'évolution automatique.
- **Génération suivante / précédente** : avance ou revient dans l'historique.
- **Réinitialiser** : revient à la grille de départ de la simulation.
- **Conway / HighLife** : change la règle utilisée.
- **Topologie torique** : active ou désactive le raccordement des bords.
- **Calcul parallèle** : active ou désactive le calcul avec plusieurs fils d'exécution.
- **Motifs** : ajoute un planeur, un clignotant ou un bloc.
- **Enregistrer** : écrit la grille courante dans `grille_sauvegardee.txt`.
- **Tests** : exécute les tests et affiche leur résultat dans le terminal.

Dans la grille : clic gauche pour inverser une cellule ordinaire, clic droit pour placer un obstacle mort, clic molette pour placer un obstacle vivant.

Raccourcis : Espace (pause/reprise), flèche droite (avancer d'une génération lorsque la simulation est en pause), flèche gauche (reculer), flèches haut/bas (accélérer/ralentir), touches 1 à 6 ou G/C/B/V/P/K (poser un motif sous la souris), Échap (quitter). Les motifs proposés sont le planeur, le clignotant, le bloc, le vaisseau, le pulsar et le canon de Gosper.

## 5. Format des fichiers

La première ligne contient le nombre de lignes et de colonnes. Chaque ligne suivante contient les cellules séparées par des espaces :

- `0` : cellule morte
- `1` : cellule vivante
- `2` : obstacle mort
- `3` : obstacle vivant

Exemple :

```text
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

## 6. Architecture

- `include/jeu` : déclarations des classes du moteur.
- `src` : implémentation du moteur, des règles, des motifs, des entrées/sorties et des tests.
- `gui` : affichage SFML et interface graphique.
- `app/main.cpp` : point d'entrée et choix du mode.
- `tests` : exécutable de tests.
- `data` : grilles d'exemple.
- `docs` : diagrammes UML au format Mermaid.

Les classes `EtatCellule` et `Regle` sont deux hiérarchies indépendantes. `Cellule`, `Grille` et `Jeu` représentent le modèle métier. La GUI ne contient pas les règles de calcul : elle utilise le moteur.
