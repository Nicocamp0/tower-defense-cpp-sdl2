#include "Tile.h"

/*
Tile represente une case de la carte du jeu, 
qui peut être de différents types (mur, chemin, point de départ, point d'arrivée, 
ou zone constructible).
Elle fournit des méthodes pour obtenir et modifier le type de la tile,
 ainsi qu'un constructeur pour initialiser la tile avec un type spécifique.
  Par défaut on a initialisée une tile comme un mur.    

*/
Tile::Tile(TileType type)
    : type_(type) {}

TileType Tile::getType() const noexcept {
    return type_;
}

void Tile::setType(TileType type) noexcept {
    type_ = type;
}
