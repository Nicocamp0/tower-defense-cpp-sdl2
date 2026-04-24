#include "SniperTower.h"
/*

SniperTower représente une tour de sniper dans le jeu. Elle est de couleur verte.
Elle fournit une portée élevée(100.0f), des dégâts très élevés(20), et une vitesse d'attaque relativement lente(0.3f).
La méthode update gère la logique de ciblage et d'attaque de la tour.
*/

SniperTower::SniperTower(
    float x,
    float y,
    const TowerStats& stats, SDL_Color color)
    : Tower(x, y, stats, color) {}

void SniperTower::update(
    float deltaTime,
    std::vector<std::shared_ptr<Enemy>>& enemies,
    std::vector<std::unique_ptr<Projectile>>& projectiles) {
    avancerCooldown(deltaTime);

    const std::shared_ptr<Enemy> cible = trouverCible(enemies);
    if (!cible) {
        return;
    }

    orienterVersCible(*cible, deltaTime);
    if (!cooldownPret()) {
        return;
    }

    tirerProjectile(projectiles, cible, 6.0f);
    addExperience(3);
    resetCooldown();
}
