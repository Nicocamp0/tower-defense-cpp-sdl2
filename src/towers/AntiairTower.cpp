#include "AntiairTower.h"
/*
Antiair represente une tour spécialisée dans l'attaque des ennemis volants elle est de couleur Bleu clair.
Elle fournit une portée décente(100.0f), des dégâts modérés(10), et une vitesse d'attaque relativement rapide pour permettre de contrer efficacement les ennemis aériens.
La méthode update gère la logique de ciblage et d'attaque de la tour.
Elle cherche d'abord une cible parmi les ennemis présents, en se concentrant uniquement sur les ennemis volants grâce à la méthode peutCibler. 
Si une cible est trouvée, la tour s'oriente vers elle en utilisant la méthode orienterVersCible, et si le cooldown d'attaque est prêt, elle tire un projectile vers la cible en utilisant la méthode tirerProjectile. 
Cette tour est essentielle pour défendre contre les ennemis aériens qui peuvent traverser les obstacles et menacer les défenses du joueur, ajoutant une couche de stratégie dans le choix des tours à construire pour faire face à différentes vagues d'ennemis.    
*/

AntiairTower::AntiairTower(
    float x,
    float y,
    const TowerStats&stats, SDL_Color color)
    : Tower(x, y, stats, color) {}

void AntiairTower::update(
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

    tirerProjectile(projectiles, cible, 8.0f);
    addExperience(2);
    resetCooldown();
}

bool AntiairTower::peutCibler(const Enemy& enemy) const noexcept {
    return enemy.estVolant();
}
