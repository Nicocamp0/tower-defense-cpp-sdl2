#pragma once

#include "Tower.h"
#include <SDL.h> 

class CannonTower final : public Tower {
public:
    explicit CannonTower(
        float x,
        float y,
        const TowerStats& stats = TowerStats{
            140.0f, // range
            125,    // damage
            0.62f,  // attackSpeed (tirs/seconde)
            45.0f,  // rotationSpeed
            250.0f  // projectileSpeed
        },SDL_Color color = SDL_Color{52, 122, 235, 255});

    void update(
        float deltaTime,
        std::vector<std::unique_ptr<Enemy>>& enemies,
        std::vector<std::unique_ptr<Projectile>>& projectiles) override;
};
