#include "FreezingTower.h"
/*
FreezingTower représente une tour de gel dans le jeu. Elle est de couleur bleue.
Elle fournit une portée modérée(60.0f), des dégâts modérés(8), et une vitesse d'attaque relativement lente(0.7f).
La méthode update gère la logique de ciblage et d'attaque de la tour.
*/

FreezingTower::FreezingTower(
    float x,
    float y,
    const TowerStats& stats, SDL_Color color)
    : Tower(x, y, stats, color) {}
void FreezingTower::update(
    float deltaTime,
    std::vector<std::shared_ptr<Enemy>>& enemies,
    std::vector<std::unique_ptr<Projectile>>& projectiles) {
    (void)projectiles;
    avancerCooldown(deltaTime);

    const std::shared_ptr<Enemy> cible = trouverCible(enemies);
    if (!cible) {
        return;
    }

    orienterVersCible(*cible, deltaTime);
    if (!cooldownPret()) {
        return;
    }

    cible->subirDegats(getDamage());
    cible->appliquerRalentissement(0.55f, 1.2f);
    addExperience(2);
    resetCooldown();
}
