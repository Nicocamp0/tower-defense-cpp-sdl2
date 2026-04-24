#include "BasicTower.h"
/*
BasicTower représente une tour de base dans le jeu. Elle est de couleur grise.
Elle fournit une portée modérée(50.0f), des dégâts modérés(5), et une vitesse d'attaque relativement lente(1.0f).
La méthode update gère la logique de ciblage et d'attaque de la tour.
*/

BasicTower::BasicTower(float x, float y, const TowerStats&stats, SDL_Color color)
    : Tower(x, y, stats, color) {}

void BasicTower::update(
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

    tirerProjectile(projectiles, cible, 10.0f);
    addExperience(2);
    resetCooldown();
}
