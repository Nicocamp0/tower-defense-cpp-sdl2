#include "BasicTower.h"

BasicTower::BasicTower(float x, float y, const TowerStats&stats, SDL_Color color)
    : Tower(x, y, stats, color) {}

void BasicTower::update(
    float deltaTime,
    std::vector<std::unique_ptr<Enemy>>& enemies,
    std::vector<std::unique_ptr<Projectile>>& projectiles) {
    avancerCooldown(deltaTime);

    if (!cooldownPret()) {
        return;
    }

    Enemy* cible = trouverCible(enemies);
    if (cible == nullptr) {
        return;
    }

    tirerProjectile(projectiles, cible, 10.0f);

    resetCooldown();
}
