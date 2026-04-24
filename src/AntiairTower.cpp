#include "AntiairTower.h"

AntiairTower::AntiairTower(
    float x,
    float y,
    const TowerStats&stats, SDL_Color color)
    : Tower(x, y, stats, color) {}

void AntiairTower::update(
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

    tirerProjectile(projectiles, cible, 8.0f);
    resetCooldown();
}

bool AntiairTower::peutCibler(const Enemy& enemy) const noexcept {
    return enemy.estVolant();
}
