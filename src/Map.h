#pragma once

#include "Tile.h"

#include <cstddef>
#include <utility>
#include <vector>
#include <string>

class Map {
public:
    using GridPosition = std::pair<int, int>;

    Map() = default;
    Map(std::size_t largeur, std::size_t hauteur, TileType typeInitial = TileType::Wall);

    [[nodiscard]] std::size_t getLargeur() const noexcept;
    [[nodiscard]] std::size_t getHauteur() const noexcept;
    [[nodiscard]] bool estDansLesBornes(std::size_t x, std::size_t y) const noexcept;

    //attention je lève std::out_of_range si x/y sont invalides .
    Tile& at(std::size_t x, std::size_t y);
    const Tile& at(std::size_t x, std::size_t y) const;

    //redimensionne la carte et remplit toutes les cases avec le type donné.
    void resize(std::size_t largeur, std::size_t hauteur, TileType typeInitial = TileType::Wall);

    //fontcion pour creer une carte a partir de ascii
    bool chargerTxt(const std::string& fichier);

    //retour vecteur vide si pas de chemin trouve
    [[nodiscard]] std::vector<GridPosition> extraireChemin() const;
    [[nodiscard]] bool hasStartAndEnd() const noexcept;
    [[nodiscard]] GridPosition getStartPosition() const noexcept;
    [[nodiscard]] GridPosition getEndPosition() const noexcept;
    [[nodiscard]] const std::vector<GridPosition>& getBuildablePositions() const noexcept;

private:
    std::vector<std::vector<Tile>> tiles_{};
    GridPosition start_{-1, -1};
    GridPosition end_{-1, -1};
    std::vector<GridPosition> buildablePositions_{};
};
