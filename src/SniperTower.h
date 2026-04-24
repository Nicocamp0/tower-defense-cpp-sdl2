#pragma once

#include "Tower.h"
#include <SDL.h> 

class SniperTower final : public Tower {
public:
    explicit SniperTower(
        float x,
        float y,
        const TowerStats& stats = TowerStats{
            260.0f, // range
            85,     // damage
            0.74f,  // attackSpeed (tirs/seconde)
            55.0f,  // rotationSpeed
            620.0f  // projectileSpeed
        },SDL_Color color = SDL_Color{52, 122, 235, 255});

    void update(
        float deltaTime,
        std::vector<std::unique_ptr<Enemy>>& enemies,
        std::vector<std::unique_ptr<Projectile>>& projectiles) override;
};
