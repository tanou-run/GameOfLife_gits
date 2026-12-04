#include "jeu/ModeGraphique.hpp"
#include "jeu/VueGrille.hpp"
#include "jeu/EntreesSorties.hpp"
#include "jeu/Jeu.hpp"
#include "jeu/Motif.hpp"
#include "jeu/Tests.hpp"

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <iostream>
#include <memory>
#include <optional>
#include <optional>
#include <string>
#include <vector>

namespace jeu {
namespace {

bool chargerPolice(sf::Font& police) {
    const char* chemins[] = {
        "assets/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf",
        "C:/Windows/Fonts/arial.ttf"
    };
    for (const char* chemin : chemins) {
        if (police.openFromFile(chemin)) return true;
    }
    return false;
}

class Bouton {
public:
    Bouton(const sf::Font& police, const std::string& texte, sf::Vector2f position,
           sf::Vector2f taille)
        : forme_(taille), texte_(police, texte, 16) {
        forme_.setPosition(position);
        forme_.setFillColor(sf::Color(48, 59, 76));
        forme_.setOutlineThickness(1.f);
        forme_.setOutlineColor(sf::Color(85, 100, 122));
        texte_.setFillColor(sf::Color::White);
        centrerTexte();
    }
    void definirTexte(const std::string& texte) {
        texte_.setString(texte);
        centrerTexte();
    }
    void dessiner(sf::RenderWindow& fenetre, sf::Vector2f souris) {
        const bool survole = forme_.getGlobalBounds().contains(souris);
        forme_.setFillColor(survole ? sf::Color(65, 91, 120) : sf::Color(48, 59, 76));
        fenetre.draw(forme_);
        fenetre.draw(texte_);
    }
    bool contient(sf::Vector2f point) const { return forme_.getGlobalBounds().contains(point); }
private:
    sf::RectangleShape forme_;
    sf::Text texte_;
    void centrerTexte() {
        const auto limites = texte_.getLocalBounds();
        const auto position = forme_.getPosition();
        const auto taille = forme_.getSize();
        texte_.setPosition({position.x + (taille.x - limites.size.x) / 2.f - limites.position.x,
                            position.y + (taille.y - limites.size.y) / 2.f - limites.position.y - 2.f});
    }
};

void dessinerTexte(sf::RenderWindow& fenetre, const sf::Font& police,
                   const std::string& contenu, sf::Vector2f position,
                   unsigned taille = 17, sf::Color couleur = sf::Color(225, 231, 240)) {
    sf::Text texte(police, contenu, taille);
    texte.setPosition(position);
    texte.setFillColor(couleur);
    fenetre.draw(texte);
}

void poserMotif(Grille& grille, char code, int ligne, int colonne) {
    std::vector<std::string> forme;
    switch (code) {
        case 'G': forme = {".O.", "..O", "OOO"}; break;
        case 'C': forme = {"OOO"}; break;
        case 'B': forme = {"OO", "OO"}; break;
        case 'V': forme = {".O..O", "O...O", "....O", "O..O."}; break;
        case 'P': forme = {
            "..OOO...OOO..", ".O....O.O....O", "O.....O.O.....O", "O.....O.O.....O",
            "O.....O.O.....O", ".O....O.O....O", "..OOO...OOO..", 
            "..OOO...OOO..", ".O....O.O....O", "O.....O.O.....O", "O.....O.O.....O",
            "O.....O.O.....O", ".O....O.O....O", "..OOO...OOO.."}; break;
        case 'K': {
            // Canon Gosper : coordonnées classiques dans une zone de 36 x 9.
            const int points[][2] = {
                {5,1},{5,2},{6,1},{6,2}, {5,11},{6,11},{7,11},{4,12},{8,12},{3,13},{9,13},{3,14},{9,14},{6,15},{4,16},{8,16},{5,17},{6,17},{7,17},{6,18},
                {3,21},{4,21},{5,21},{3,22},{4,22},{5,22},{2,23},{6,23},{1,25},{2,25},{6,25},{7,25},
                {3,35},{4,35},{3,36},{4,36}};
            for (const auto& point : points) {
                const int y = ligne + point[0] - 1, x = colonne + point[1] - 1;
                if (y >= 0 && y < grille.lignes() && x >= 0 && x < grille.colonnes())
                    grille.cellule(y, x).definirEtat(EtatVivant::obtenir());
            }
            return;
        }
        default: return;
    }
    for (std::size_t y = 0; y < forme.size(); ++y)
        for (std::size_t x = 0; x < forme[y].size(); ++x)
            if (forme[y][x] == 'O' || forme[y][x] == '1') {
                const int l = ligne + static_cast<int>(y), c = colonne + static_cast<int>(x);
                if (l >= 0 && l < grille.lignes() && c >= 0 && c < grille.colonnes())
                    grille.cellule(l, c).definirEtat(EtatVivant::obtenir());
            }
}

} // namespace

void lancerModeGraphique() {
    sf::RenderWindow fenetre(sf::VideoMode({1100u, 790u}), "Jeu de la Vie - Menu graphique");
    fenetre.setFramerateLimit(60);

    sf::Font police;
    if (!chargerPolice(police)) {
        std::cerr << "Police introuvable. Placez DejaVuSans.ttf dans assets/.\n";
        return;
    }

    Grille grille(25, 35);
    Motif::placerPlaneur(grille, 10, 10);
    Jeu partie(grille);
    RegleConway conway;
    RegleHighLife highlife;
    const Regle* regle = &conway;
    VueGrille vue;

    // Etat de fonctionnement de la simulation et option de calcul parallele.
    bool enCours = false;
    bool parallele = false;
    bool menuAide = false;
    // Delai entre deux generations : 0.20 seconde correspond a environ 5 gen/s.
    float delai = 0.20f;
    sf::Clock horloge;
    std::string message = "Pret. Chargez une grille ou placez un motif.";

    const float x = 25.f, largeur = 245.f, hauteur = 32.f, espace = 5.f;
    std::vector<Bouton> boutons;
    auto ajouter = [&](const std::string& nom, int ligne) {
        boutons.emplace_back(police, nom, sf::Vector2f{x, 105.f + ligne * (hauteur + espace)},
                             sf::Vector2f{largeur, hauteur});
    };
    ajouter("Charger data/blinker.txt", 0);
    ajouter("Charger data/planeur.txt", 1);
    ajouter("Nouvelle grille vide", 2);
    ajouter("Charger un fichier...", 3);
    ajouter("Demarrer / Pause", 4);
    ajouter("Generation suivante", 5);
    ajouter("Generation precedente", 6);
    ajouter("Reinitialiser", 7);
    ajouter("Changer Conway / HighLife", 8);
    ajouter("Activer / desactiver tore", 9);
    ajouter("Calcul parallele", 10);
    ajouter("Placer un planeur", 11);
    ajouter("Placer un clignotant", 12);
    ajouter("Placer un bloc", 13);
    ajouter("Enregistrer la grille", 14);
    ajouter("Lancer les tests", 15);

    const sf::FloatRect zone({305.f, 105.f}, {765.f, 545.f});

    while (fenetre.isOpen()) {
        while (const std::optional<sf::Event> evenement = fenetre.pollEvent()) {
            if (evenement->is<sf::Event::Closed>()) fenetre.close();
            if (const auto* touche = evenement->getIf<sf::Event::KeyPressed>()) {
                if (touche->code == sf::Keyboard::Key::Escape) fenetre.close();
                if (touche->code == sf::Keyboard::Key::Space) enCours = !enCours;
                if (touche->code == sf::Keyboard::Key::Right && !enCours) { partie.avancer(*regle, parallele); message = "Generation suivante."; }
                if (touche->code == sf::Keyboard::Key::Left) {
                    message = partie.retourArriere()
                        ? "Retour a la generation precedente."
                        : "Aucun retour disponible.";
                }
                if (touche->code == sf::Keyboard::Key::R) { partie.reinitialiser(); enCours = false; message = "Grille reinitialisee."; }
                if (touche->code == sf::Keyboard::Key::Up) { delai = std::max(0.03f, delai - 0.03f); message = "Vitesse augmentee."; }
                if (touche->code == sf::Keyboard::Key::Down) { delai = std::min(1.5f, delai + 0.03f); message = "Vitesse diminuee."; }
                // Les motifs sont places a la position actuelle du pointeur.
                char codeMotif = 0;
                if (touche->code == sf::Keyboard::Key::G || touche->code == sf::Keyboard::Key::Num1) codeMotif = 'G';
                if (touche->code == sf::Keyboard::Key::C || touche->code == sf::Keyboard::Key::Num2) codeMotif = 'C';
                if (touche->code == sf::Keyboard::Key::B || touche->code == sf::Keyboard::Key::Num3) codeMotif = 'B';
                if (touche->code == sf::Keyboard::Key::V || touche->code == sf::Keyboard::Key::Num4) codeMotif = 'V';
                if (touche->code == sf::Keyboard::Key::P || touche->code == sf::Keyboard::Key::Num5) codeMotif = 'P';
                if (touche->code == sf::Keyboard::Key::K || touche->code == sf::Keyboard::Key::Num6) codeMotif = 'K';
                if (codeMotif != 0) {
                    const sf::Vector2f pointeur = fenetre.mapPixelToCoords(sf::Mouse::getPosition(fenetre));
                    if (zone.contains(pointeur)) {
                        const int colonne = static_cast<int>((pointeur.x - zone.position.x) / (zone.size.x / partie.grille().colonnes()));
                        const int ligne = static_cast<int>((pointeur.y - zone.position.y) / (zone.size.y / partie.grille().lignes()));
                        grille = partie.grille(); poserMotif(grille, codeMotif, ligne, colonne); partie = Jeu(grille);
                        message = std::string("Motif ") + codeMotif + " pose sous la souris.";
                    } else message = "Placez la souris dans la grille avant de choisir un motif.";
                }
            }
            if (const auto* clic = evenement->getIf<sf::Event::MouseButtonPressed>()) {
                const sf::Vector2f position = fenetre.mapPixelToCoords(clic->position);
                if (zone.contains(position)) {
                    const int colonne = static_cast<int>((position.x - zone.position.x) / (zone.size.x / partie.grille().colonnes()));
                    const int ligne = static_cast<int>((position.y - zone.position.y) / (zone.size.y / partie.grille().lignes()));
                    grille = partie.grille();
                    if (clic->button == sf::Mouse::Button::Left) {
                        const char symbole = grille.cellule(ligne, colonne).etat().symbole();
                        if (symbole == '0') grille.cellule(ligne, colonne).definirEtat(EtatVivant::obtenir());
                        else if (symbole == '1') grille.cellule(ligne, colonne).definirEtat(EtatMort::obtenir());
                        message = "Cellule modifiee.";
                        partie = Jeu(grille);
                    } else if (clic->button == sf::Mouse::Button::Right) {
                        grille.cellule(ligne, colonne).definirEtat(EtatObstacle::mort());
                        partie = Jeu(grille);
                        message = "Obstacle mort ajoute.";
                    } else if (clic->button == sf::Mouse::Button::Middle) {
                        grille.cellule(ligne, colonne).definirEtat(EtatObstacle::vivant());
                        partie = Jeu(grille);
                        message = "Obstacle vivant ajoute.";
                    }
                } else if (clic->button == sf::Mouse::Button::Left) {
                    for (std::size_t i = 0; i < boutons.size(); ++i) {
                        if (!boutons[i].contient(position)) continue;
                        try {
                            switch (i) {
                                case 0:
                                    grille = EntreesSorties::lireGrille("data/blinker.txt");
                                    partie = Jeu(grille);
                                    enCours = false;
                                    message = "Grille blinker chargee.";
                                    break;
                                case 1:
                                    grille = EntreesSorties::lireGrille("data/planeur.txt");
                                    partie = Jeu(grille);
                                    enCours = false;
                                    message = "Grille planeur chargee.";
                                    break;
                                case 2:
                                    grille = Grille(25, 35);
                                    partie = Jeu(grille);
                                    enCours = false;
                                    message = "Nouvelle grille vide de 25 x 35.";
                                    break;
                                case 3: {
                                    std::string chemin;
                                    std::cout << "Chemin du fichier a charger : ";
                                    std::cin >> chemin;
                                    grille = EntreesSorties::lireGrille(chemin);
                                    partie = Jeu(grille);
                                    enCours = false;
                                    message = "Fichier charge : " + chemin;
                                    break;
                                }
                                case 4:
                                    enCours = !enCours;
                                    message = enCours
                                        ? "Simulation demarree."
                                        : "Simulation en pause.";
                                    break;
                                case 5:
                                    partie.avancer(*regle, parallele);
                                    message = "Generation suivante.";
                                    break;
                                case 6:
                                    message = partie.retourArriere()
                                        ? "Retour effectue."
                                        : "Aucune generation precedente.";
                                    break;
                                case 7:
                                    partie.reinitialiser();
                                    enCours = false;
                                    message = "Grille reinitialisee.";
                                    break;
                                case 8:
                                    regle = (regle == &conway)
                                        ? static_cast<const Regle*>(&highlife)
                                        : static_cast<const Regle*>(&conway);
                                    message = std::string("Regle : ") + regle->nom();
                                    break;
                                case 9:
                                    grille = partie.grille();
                                    grille.definirTopologie(
                                        grille.topologie() == Topologie::Classique
                                            ? Topologie::Torique
                                            : Topologie::Classique
                                    );
                                    partie = Jeu(grille);
                                    message = grille.topologie() == Topologie::Torique
                                        ? "Topologie torique."
                                        : "Topologie classique.";
                                    break;
                                case 10:
                                    parallele = !parallele;
                                    message = parallele
                                        ? "Calcul parallele active."
                                        : "Calcul parallele desactive.";
                                    break;
                                case 11:
                                    grille = partie.grille();
                                    Motif::placerPlaneur(
                                        grille,
                                        grille.lignes() / 2,
                                        grille.colonnes() / 2
                                    );
                                    partie = Jeu(grille);
                                    message = "Planeur ajoute.";
                                    break;
                                case 12:
                                    grille = partie.grille();
                                    Motif::placerClignotant(
                                        grille,
                                        grille.lignes() / 2,
                                        grille.colonnes() / 2
                                    );
                                    partie = Jeu(grille);
                                    message = "Clignotant ajoute.";
                                    break;
                                case 13:
                                    grille = partie.grille();
                                    Motif::placerBloc(
                                        grille,
                                        grille.lignes() / 2,
                                        grille.colonnes() / 2
                                    );
                                    partie = Jeu(grille);
                                    message = "Bloc ajoute.";
                                    break;
                                case 14:
                                    EntreesSorties::enregistrerGrille(
                                        partie.grille(),
                                        "grille_sauvegardee.txt"
                                    );
                                    message =
                                        "Grille enregistree dans grille_sauvegardee.txt.";
                                    break;
                                case 15:
                                    message = "Resultat des tests affiche dans la console.";
                                    lancerTests();
                                    break;
                            }
                        } catch (const std::exception& erreur) { message = std::string("Erreur : ") + erreur.what(); }
                    }
                }
            }
        }

        // Fait avancer automatiquement la simulation lorsque le delai est ecoule.
        if (enCours && horloge.getElapsedTime().asSeconds() >= delai) {
            partie.avancer(*regle, parallele);
            horloge.restart();
            if (partie.estStable(*regle, parallele)) { enCours = false; message = "Simulation stable."; }
        }

        fenetre.clear(sf::Color(20, 25, 34));
        dessinerTexte(fenetre, police, "JEU DE LA VIE", {25.f, 25.f}, 27, sf::Color(120, 210, 170));
        dessinerTexte(fenetre, police, "Menu interactif - SFML 3", {25.f, 62.f}, 15);
        sf::Vector2f souris = fenetre.mapPixelToCoords(sf::Mouse::getPosition(fenetre));
        for (auto& bouton : boutons) bouton.dessiner(fenetre, souris);

        // Affiche la grille et les informations actualisees de la simulation.
        vue.dessiner(fenetre, partie.grille(), zone);
        dessinerTexte(fenetre, police, "Generation : " + std::to_string(partie.generation()), {305.f, 675.f}, 17);
        dessinerTexte(fenetre, police, "Cellules vivantes : " + std::to_string(partie.grille().nombreVivantes()), {500.f, 675.f}, 17);
        dessinerTexte(fenetre, police, "Regle : " + std::string(regle->nom()), {305.f, 705.f}, 15);
        dessinerTexte(fenetre, police, "Vitesse : " + std::to_string(static_cast<int>(1.f/delai)) + " gen/s", {500.f, 705.f}, 15);
        dessinerTexte(fenetre, police, "COMMANDES : Espace pause | Droite : 1 iteration (en pause) | Gauche : retour", {25.f, 735.f}, 12);
        dessinerTexte(fenetre, police, "Haut/Bas : vitesse | 1-6 ou G C B V P K : motifs | Echap : quitter", {25.f, 750.f}, 12);
        dessinerTexte(fenetre, police, message, {305.f, 78.f}, 14, sf::Color(245, 205, 115));
        fenetre.display();
    }
}
}
