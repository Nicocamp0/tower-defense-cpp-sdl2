#include "FreezingTower.h"

FreezingTower::FreezingTower(
    float x,
    float y,
    const TowerStats& stats, SDL_Color color)
    : Tower(x, y, stats, color) {}
void FreezingTower::update(
    float deltaTime,
    std::vector<std::unique_ptr<Enemy>>& enemies,
    std::vector<std::unique_ptr<Projectile>>& projectiles) {
    (void)projectiles;
    avancerCooldown(deltaTime);

    if (!cooldownPret()) {
        return;
    }

    Enemy* cible = trouverCible(enemies);
    if (cible == nullptr) {
        return;
    }

    cible->subirDegats(getDamage());
    cible->appliquerRalentissement(0.55f, 1.2f);
    resetCooldown();
}
