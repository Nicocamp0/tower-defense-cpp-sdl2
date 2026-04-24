#include "Tile.h"

Tile::Tile(TileType type)
    : type_(type) {}

TileType Tile::getType() const noexcept {
    return type_;
}

void Tile::setType(TileType type) noexcept {
    type_ = type;
}
