#include "Map.h"

#include <algorithm>
#include <array>
#include <fstream>
#include <queue>
#include <string>
#include <stdexcept>
/*
Ce fichier contient l'implémentation de la classe Map, qui représente la carte du jeu.
La classe Map gère une grille de tuiles (Tile) qui composent la carte,
 ainsi que les positions de départ et d'arrivée pour les ennemis, 
et les positions constructibles pour les tours. 
Elle fournit des méthodes pour accéder aux tuiles, 
redimensionner la carte, charger une carte à partir du fichier texte,
 et extraire le chemin que les ennemis doivent suivre de la position de départ 
 à la position d'arrivée

*/

Map::Map(std::size_t largeur, std::size_t hauteur, TileType typeInitial) {
    resize(largeur, hauteur, typeInitial);
}

std::size_t Map::getLargeur() const noexcept {
    if (tiles_.empty()) {
        return 0;
    }
    return tiles_.front().size();
}

std::size_t Map::getHauteur() const noexcept {
    return tiles_.size();
}

bool Map::estDansLesBornes(std::size_t x, std::size_t y) const noexcept {
    return y < getHauteur() && x < getLargeur();
}

Tile& Map::at(std::size_t x, std::size_t y) {
    if (!estDansLesBornes(x, y)) {
        throw std::out_of_range("Map::at - coordonnees hors bornes");
    }
    return tiles_[y][x];
}

const Tile& Map::at(std::size_t x, std::size_t y) const {
    if (!estDansLesBornes(x, y)) {
        throw std::out_of_range("Map::at - coordonnees hors bornes");
    }
    return tiles_[y][x];
}

void Map::resize(std::size_t largeur, std::size_t hauteur, TileType typeInitial) {
    tiles_.assign(hauteur, std::vector<Tile>(largeur, Tile{typeInitial}));
    start_ = {-1, -1};
    end_ = {-1, -1};
    buildablePositions_.clear();
}

bool Map::hasStartAndEnd() const noexcept {
    return start_.first >= 0 && start_.second >= 0 && end_.first >= 0 && end_.second >= 0;
}

Map::GridPosition Map::getStartPosition() const noexcept {
    return start_;
}

Map::GridPosition Map::getEndPosition() const noexcept {
    return end_;
}

const std::vector<Map::GridPosition>& Map::getBuildablePositions() const noexcept {
    return buildablePositions_;
}

std::vector<Map::GridPosition> Map::extraireChemin() const {
    const int largeur = static_cast<int>(getLargeur());
    const int hauteur = static_cast<int>(getHauteur());

    if (largeur <= 0 || hauteur <= 0 || !hasStartAndEnd()) {
        return {};
    }

    const GridPosition depart = start_;
    const GridPosition arrivee = end_;

    auto estTraversable = [](TileType type) {
        return type == TileType::Path || type == TileType::Start || type == TileType::End;
    };

    std::queue<GridPosition> file{};
    std::vector<std::vector<bool>> visite(static_cast<std::size_t>(hauteur), std::vector<bool>(static_cast<std::size_t>(largeur), false));
    std::vector<std::vector<GridPosition>> parent(
        static_cast<std::size_t>(hauteur), std::vector<GridPosition>(static_cast<std::size_t>(largeur), {-1, -1}));

    file.push(depart);
    visite[static_cast<std::size_t>(depart.second)][static_cast<std::size_t>(depart.first)] = true;

    constexpr std::array<std::pair<int, int>, 4> directions{
        std::pair<int, int>{1, 0},
        std::pair<int, int>{-1, 0},
        std::pair<int, int>{0, 1},
        std::pair<int, int>{0, -1}};

    bool trouve = false;

    while (!file.empty() && !trouve) {
        const auto [x, y] = file.front();
        file.pop();

        if (x == arrivee.first && y == arrivee.second) {
            trouve = true;
            break;
        }

        for (const auto [dx, dy] : directions) {
            const int nx = x + dx;
            const int ny = y + dy;

            if (nx < 0 || ny < 0 || nx >= largeur || ny >= hauteur) {
                continue;
            }

            if (visite[static_cast<std::size_t>(ny)][static_cast<std::size_t>(nx)]) {
                continue;
            }

            const TileType typeVoisin = tiles_[static_cast<std::size_t>(ny)][static_cast<std::size_t>(nx)].getType();
            if (!estTraversable(typeVoisin)) {
                continue;
            }

            visite[static_cast<std::size_t>(ny)][static_cast<std::size_t>(nx)] = true;
            parent[static_cast<std::size_t>(ny)][static_cast<std::size_t>(nx)] = {x, y};
            file.push({nx, ny});
        }
    }

    if (!trouve) {
        return {};
    }

    //on reconstruit notre chemin de end a start puis on l' inverse.
    std::vector<GridPosition> cheminInverse{};
    for (GridPosition courant = arrivee; courant.first >= 0 && courant.second >= 0;) {
        cheminInverse.push_back(courant);
        if (courant == depart) {
            break;
        }

        courant = parent[static_cast<std::size_t>(courant.second)][static_cast<std::size_t>(courant.first)];
    }

    if (cheminInverse.empty() || cheminInverse.back() != depart) {
        return {};
    }

    std::reverse(cheminInverse.begin(), cheminInverse.end());
    return cheminInverse;
}


bool Map::chargerTxt(const std::string& fichier) {
    std::ifstream file(fichier);
    if (!file.is_open()) {
        return false;
    }

    std::vector<std::string> lignes{};
    std::string ligne{};
    while (std::getline(file, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        lignes.push_back(ligne);
    }

    if (lignes.empty()) {
        return false;
    }

    const std::size_t hauteur = lignes.size();
    const std::size_t largeur = lignes.front().size();
    if (largeur == 0) {
        return false;
    }

    for (std::size_t y = 0; y < hauteur; ++y) {
        if (lignes[y].size() != largeur) {
            return false;
        }
    }

    std::size_t nbStart = 0U;
    std::size_t nbEnd = 0U;
    for (std::size_t y = 0; y < hauteur; ++y) {
        for (std::size_t x = 0; x < largeur; ++x) {
            const char symbole = lignes[y][x];
            switch (symbole) {
                case '#':   //mur
                case '.':   //chemin
                case 'S':   //start
                case 'E':  //end
                case 'B':  //buildable pour placements tours
                    break;
                default:
                    return false;
            }

            if (symbole == 'S') {
                ++nbStart;
            } else if (symbole == 'E') {
                ++nbEnd;
            }
        }
    }

    if (nbStart != 1U || nbEnd != 1U) {
        return false;
    }

    resize(largeur, hauteur, TileType::Wall);
    for (std::size_t y = 0; y < hauteur; ++y) {
        for (std::size_t x = 0; x < largeur; ++x) {
            const char symbole = lignes[y][x];
            const GridPosition position{static_cast<int>(x), static_cast<int>(y)};

            switch (symbole) {
                case '#':
                    at(x, y).setType(TileType::Wall);
                    break;
                case '.':
                    at(x, y).setType(TileType::Path);
                    break;
                case 'S':
                    at(x, y).setType(TileType::Start);
                    start_ = position;
                    break;
                case 'E':
                    at(x, y).setType(TileType::End);
                    end_ = position;
                    break;
                case 'B':
                    at(x, y).setType(TileType::Buildable);
                    buildablePositions_.push_back(position);
                    break;
            }
        }
    }

    return true;
}
