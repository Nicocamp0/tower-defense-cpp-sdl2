#include "CannonTower.h"
/*
CannonTower représente une tour de canon dans le jeu. Elle est de couleur brun.
Elle fournit une portée modérée(75.0f), des dégâts élevés(15), et une vitesse d'attaque relativement lente(0.5f).
La méthode update gère la logique de ciblage et d'attaque de la tour.
*/
CannonTower::CannonTower(
    float x,
    float y,
    const TowerStats& stats, SDL_Color color)
    : Tower(x, y, stats, color) {}

void CannonTower::update(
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

    tirerProjectile(projectiles, cible, 14.0f);
    addExperience(2);
    resetCooldown();
}
