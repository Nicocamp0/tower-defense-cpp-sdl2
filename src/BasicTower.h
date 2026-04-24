#pragma once

#include "Tower.h"
#include <SDL.h> 

class BasicTower final : public Tower {
public:
    explicit BasicTower(
        float x,
        float y,
        const TowerStats& stats = TowerStats{
            150.0f, // range
            20,     // damage
            2.0f,   // attackSpeed (tirs/seconde)
            120.0f, // rotationSpeed
            340.0f  // projectileSpeed
        },SDL_Color color = SDL_Color{52, 122, 235, 255});

    void update(
        float deltaTime,
        std::vector<std::unique_ptr<Enemy>>& enemies,
        std::vector<std::unique_ptr<Projectile>>& projectiles) override;
};
