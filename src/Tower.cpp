#include "Tower.h"

#include "Projectile.h"

#include <algorithm>
#include <cmath>
#include <cmath>
#include <memory>

namespace {
constexpr float VITESSE_ATTAQUE_MIN = 0.05f;
} // namespace

Tower::Tower(float x, float y, const TowerStats& stats, SDL_Color couleur)
    : x_(x),
      y_(y),
      stats_(stats),
      couleur_(couleur),
      tempsDepuisDerniereAttaque_(0.0f) {
    stats_.range = std::max(0.0f, stats_.range);
    stats_.damage = std::max(0, stats_.damage);
    stats_.attackSpeed = std::max(VITESSE_ATTAQUE_MIN, stats_.attackSpeed);
    stats_.rotationSpeed = std::max(0.0f, stats_.rotationSpeed);
    stats_.projectileSpeed = std::max(1.0f, stats_.projectileSpeed);

    // Autorise un premier tir immediat apres placement.
    tempsDepuisDerniereAttaque_ = intervalleAttaqueSecondes();
}


float Tower::getX() const noexcept {
    return x_;
}

float Tower::getY() const noexcept {
    return y_;
}

const TowerStats& Tower::getStats() const noexcept {
    return stats_;
}

float Tower::getRange() const noexcept {
    return stats_.range;
}

int Tower::getDamage() const noexcept {
    return stats_.damage;
}

float Tower::getAttackSpeed() const noexcept {
    return stats_.attackSpeed;
}

float Tower::getRotationSpeed() const noexcept {
    return stats_.rotationSpeed;
}

float Tower::getProjectileSpeed() const noexcept {
    return stats_.projectileSpeed;
}

int Tower::getLevel() const noexcept {
    return level_;
}

void Tower::upgrade() {
    ++level_;

    const int bonusDegats = std::max(1, static_cast<int>(std::round(static_cast<float>(stats_.damage) * 0.20f)));
    stats_.damage += bonusDegats;
    stats_.range *= 1.08f;
    stats_.attackSpeed *= 1.10f;
}

bool Tower::peutCibler(const Enemy& enemy) const noexcept {
    return !enemy.estVolant();
}

Enemy* Tower::trouverCible(std::vector<std::unique_ptr<Enemy>>& enemies) const {
    for (const auto& enemy : enemies) {
        if (!enemy || enemy->getState() != EnemyState::Alive || enemy->estArrive()) {
            continue;
        }

        if (!peutCibler(*enemy)) {
            continue;
        }

        const float dx = enemy->getX() - x_;
        const float dy = enemy->getY() - y_;
        const float distance = std::sqrt((dx * dx) + (dy * dy));

        // distance euclidienne entre centre de la tour et centre de l'ennemi.
        if (distance <= stats_.range) {
            return enemy.get();
        }
    }

    return nullptr;
}

void Tower::tirerProjectile(std::vector<std::unique_ptr<Projectile>>& projectiles, Enemy* cible, float seuilCollision) const {
    if (cible == nullptr) {
        return;
    }

    projectiles.push_back(std::make_unique<Projectile>(
        getX(),
        getY(),
        stats_.projectileSpeed,
        cible,
        stats_.damage,
        seuilCollision));
}

void Tower::avancerCooldown(float deltaTime) noexcept {
    if (deltaTime > 0.0f) {
        tempsDepuisDerniereAttaque_ += deltaTime;
    }
}

bool Tower::cooldownPret() const noexcept {
    return tempsDepuisDerniereAttaque_ >= intervalleAttaqueSecondes();
}

void Tower::resetCooldown() noexcept {
    tempsDepuisDerniereAttaque_ = 0.0f;
}

float Tower::intervalleAttaqueSecondes() const noexcept {
    return 1.0f / stats_.attackSpeed;
}
