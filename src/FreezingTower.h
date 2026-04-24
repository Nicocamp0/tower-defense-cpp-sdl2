#pragma once

#include "Tower.h"
#include <SDL.h> 

class FreezingTower final : public Tower {
public:
    explicit FreezingTower(
        float x,
        float y,
        const TowerStats& stats = TowerStats{
            145.0f, // range
            12,     // damage
            1.05f,  // attackSpeed (tirs/seconde)
            85.0f,  // rotationSpeed
            300.0f  // projectileSpeed
        },SDL_Color color = SDL_Color{52, 122, 235, 255});

    void update(
        float deltaTime,
        std::vector<std::unique_ptr<Enemy>>& enemies,
        std::vector<std::unique_ptr<Projectile>>& projectiles) override;
};
