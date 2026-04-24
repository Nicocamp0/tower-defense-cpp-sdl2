#pragma once

#include "Tower.h"
#include <SDL.h> 

class AntiairTower final : public Tower {
public:
    explicit AntiairTower(
        float x,
        float y,
        const TowerStats& stats = TowerStats{
            200.0f, // range
            45,     // damage
            1.82f,  // attackSpeed (tirs/seconde)
            95.0f,  // rotationSpeed
            420.0f  // projectileSpeed
        },SDL_Color color = SDL_Color{52, 122, 235, 255});

    void update(
        float deltaTime,
        std::vector<std::unique_ptr<Enemy>>& enemies,
        std::vector<std::unique_ptr<Projectile>>& projectiles) override;

protected:
    bool peutCibler(const Enemy& enemy) const noexcept override;
};
