#include "Tower.h"

#include "projectiles/Projectile.h"

#include <algorithm>
#include <cmath>
#include <memory>
/*
Tower est la classe de base pour tous les types de tours dans le jeu. 
Elle gère les caractéristiques communes à toutes les tours, telles que la position, 
les statistiques (portée, dégâts, vitesse d'attaque, etc.), 
l'expérience et le niveau de la tour, ainsi que la logique de ciblage et d'attaque.
Elle fournit des méthodes pour trouver une cible parmi les ennemis présents, 
tirer un projectile vers la cible, orienter la tour vers la cible, 
et gérer le cooldown entre les attaques. 
Les classes de tours spécifiques (BasicTower, CannonTower, FreezingTower, SniperTower, AntiairTower) 
héritent de cette classe et implémentent la méthode update pour 
définir leur comportement de ciblage et d'attaque spécifique. 
Cette classe est essentielle pour la mécanique de défense du jeu,
 permettant aux tours d'interagir avec les ennemis de manière dynamique et 
 stratégique, tout en offrant une progression à travers l'expérience et 
 les niveaux pour renforcer les tours au fil du temps.    
*/

namespace {
constexpr float VITESSE_ATTAQUE_MIN = 0.05f;
constexpr float PI = 3.14159265f;
constexpr float RADIANS_VERS_DEGRES = 180.0f / PI;
constexpr int COUT_UPGRADE_BASE = 50;
constexpr float MULTIPLICATEUR_COUT_UPGRADE = 1.35f;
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

int Tower::getExperience() const noexcept {
    return experience_;
}

int Tower::getExperienceToNextLevel() const noexcept {
    return experienceToNextLevel_;
}

float Tower::getFacingAngleDegrees() const noexcept {
    return angle_;
}

int Tower::getUpgradeCost() const noexcept {
    const float cout = static_cast<float>(COUT_UPGRADE_BASE)
                       * std::pow(MULTIPLICATEUR_COUT_UPGRADE, static_cast<float>(std::max(0, level_ - 1)));
    return std::max(COUT_UPGRADE_BASE, static_cast<int>(std::round(cout)));
}

TargetingMode Tower::getTargetingMode() const noexcept {
    return targetingMode_;
}

const char* Tower::getTargetingModeLabel() const noexcept {
    switch (targetingMode_) {
        case TargetingMode::Nearest:
            return "NEAR";
        case TargetingMode::Strongest:
            return "STRONG";
    }

    return "NEAR";
}

void Tower::cycleTargetingMode() noexcept {
    targetingMode_ = (targetingMode_ == TargetingMode::Nearest)
                         ? TargetingMode::Strongest
                         : TargetingMode::Nearest;
}

void Tower::addExperience(int amount) noexcept {
    if (amount <= 0) {
        return;
    }

    experience_ += amount;
    while (experience_ >= experienceToNextLevel_) {
        experience_ -= experienceToNextLevel_;
        experienceToNextLevel_ = std::max(20, static_cast<int>(std::round(static_cast<float>(experienceToNextLevel_) * 1.35f)));
        ++level_;
        appliquerBonusNiveau(1.10f, 1.10f, 1.10f, 1.06f);
        appliquerBonusPalierSiNecessaire();
    }
}

void Tower::upgrade() {
    ++level_;
    appliquerBonusNiveau(1.10f, 1.10f, 1.10f, 1.06f);
    appliquerBonusPalierSiNecessaire();
}

bool Tower::peutCibler(const Enemy& enemy) const noexcept {
    return !enemy.estVolant();
}

std::shared_ptr<Enemy> Tower::trouverCible(std::vector<std::shared_ptr<Enemy>>& enemies) const {
    std::shared_ptr<Enemy> meilleureCible = nullptr;
    float meilleureDistanceCarree = 0.0f;
    int meilleursPv = 0;
    const float porteeCarree = stats_.range * stats_.range;

    for (const auto& enemy : enemies) {
        if (!enemy || enemy->getState() != EnemyState::Alive || enemy->estArrive()) {
            continue;
        }

        if (!peutCibler(*enemy)) {
            continue;
        }

        const float dx = enemy->getX() - x_;
        const float dy = enemy->getY() - y_;
        const float distanceCarree = (dx * dx) + (dy * dy);
        if (distanceCarree > porteeCarree) {
            continue;
        }

        if (!meilleureCible) {
            meilleureCible = enemy;
            meilleureDistanceCarree = distanceCarree;
            meilleursPv = enemy->getPointsDeVie();
            continue;
        }

        switch (targetingMode_) {
            case TargetingMode::Nearest:
                if (distanceCarree < meilleureDistanceCarree) {
                    meilleureCible = enemy;
                    meilleureDistanceCarree = distanceCarree;
                    meilleursPv = enemy->getPointsDeVie();
                }
                break;
            case TargetingMode::Strongest: {
                const int pvEnnemi = enemy->getPointsDeVie();
                if (pvEnnemi > meilleursPv || (pvEnnemi == meilleursPv && distanceCarree < meilleureDistanceCarree)) {
                    meilleureCible = enemy;
                    meilleureDistanceCarree = distanceCarree;
                    meilleursPv = pvEnnemi;
                }
                break;
            }
        }
    }

    return meilleureCible;
}

void Tower::tirerProjectile(
    std::vector<std::unique_ptr<Projectile>>& projectiles,
    const std::shared_ptr<Enemy>& cible,
    float seuilCollision) const {
    if (!cible) {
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

void Tower::orienterVersCible(const Enemy& enemy, float deltaTime) noexcept {
    if (deltaTime <= 0.0f || stats_.rotationSpeed <= 0.0f) {
        return;
    }

    const float dx = enemy.getX() - x_;
    const float dy = enemy.getY() - y_;
    if (std::abs(dx) < 0.0001f && std::abs(dy) < 0.0001f) {
        return;
    }

    // atan2 donne l'angle du vecteur tour -> cible en tenant compte du quadrant.
    const float angleCible = normaliserAngle(static_cast<float>(std::atan2(dy, dx)) * RADIANS_VERS_DEGRES);

    // Difference normalisee: la tour prend le plus court chemin, meme autour de -180/180.
    const float ecart = differenceAngleSignee(angle_, angleCible);
    const float pasMax = stats_.rotationSpeed * deltaTime;
    const float rotation = std::clamp(ecart, -pasMax, pasMax);
    angle_ = normaliserAngle(angle_ + rotation);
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

void Tower::appliquerBonusNiveau(
    float multiplicateurDegats,
    float multiplicateurPortee,
    float multiplicateurAttackSpeed,
    float multiplicateurProjectileSpeed) noexcept {
    const int degatsMajores = std::max(1, static_cast<int>(std::round(static_cast<float>(stats_.damage) * multiplicateurDegats)));
    stats_.damage = std::max(stats_.damage + 1, degatsMajores);
    stats_.range = std::max(0.0f, stats_.range * multiplicateurPortee);
    stats_.attackSpeed = std::max(VITESSE_ATTAQUE_MIN, stats_.attackSpeed * multiplicateurAttackSpeed);
    stats_.projectileSpeed = std::max(1.0f, stats_.projectileSpeed * multiplicateurProjectileSpeed);
}

void Tower::appliquerBonusPalierSiNecessaire() noexcept {
    if (!estPalierMajeur(level_)) {
        return;
    }

    appliquerBonusNiveau(1.25f, 1.10f, 1.12f, 1.12f);
}

bool Tower::estPalierMajeur(int level) noexcept {
    return level >= 4 && ((level - 4) % 3 == 0);
}

float Tower::normaliserAngle(float angleDegrees) noexcept {
    while (angleDegrees > 180.0f) {
        angleDegrees -= 360.0f;
    }
    while (angleDegrees <= -180.0f) {
        angleDegrees += 360.0f;
    }
    return angleDegrees;
}

float Tower::differenceAngleSignee(float fromDegrees, float toDegrees) noexcept {
    return normaliserAngle(toDegrees - fromDegrees);
}
