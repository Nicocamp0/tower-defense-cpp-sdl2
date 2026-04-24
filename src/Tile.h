#pragma once

// Représente le type logique d'une case de la carte.
enum class TileType {
    Wall,
    Path,
    Start,
    End,
    Buildable
};

class Tile {
public:
    Tile() = default;
    explicit Tile(TileType type);

    [[nodiscard]] TileType getType() const noexcept;
    void setType(TileType type) noexcept;

private:
    TileType type_ = TileType::Wall;
};
