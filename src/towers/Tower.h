#pragma once

#include "enemies/Enemy.h"

#include <memory>
#include <vector>
#include <array>
#include <SDL.h>

class Projectile;


struct TowerStats {
    float range = 0.0f;
    int damage = 0;
    float attackSpeed = 1.0f;
    float rotationSpeed = 0.0f;
    float projectileSpeed = 340.0f;
};

enum class TargetingMode {
    Nearest,
    Strongest
};

class Tower {
public:
    Tower(float x, float y, const TowerStats& stats, SDL_Color color);
    SDL_Color getColor() const noexcept { return couleur_; }
    virtual ~Tower() = default;

    Tower(const Tower&) = delete;
    Tower& operator=(const Tower&) = delete;
    Tower(Tower&&) = delete;
    Tower& operator=(Tower&&) = delete;

    virtual void update(
        float deltaTime,
        std::vector<std::shared_ptr<Enemy>>& enemies,
        std::vector<std::unique_ptr<Projectile>>& projectiles) = 0;

    [[nodiscard]] float getX() const noexcept;
    [[nodiscard]] float getY() const noexcept;
    [[nodiscard]] const TowerStats& getStats() const noexcept;
    [[nodiscard]] float getRange() const noexcept;
    [[nodiscard]] int getDamage() const noexcept;
    [[nodiscard]] float getAttackSpeed() const noexcept;
    [[nodiscard]] float getRotationSpeed() const noexcept;
    [[nodiscard]] float getProjectileSpeed() const noexcept;
    [[nodiscard]] int getLevel() const noexcept;
    [[nodiscard]] int getExperience() const noexcept;
    [[nodiscard]] int getExperienceToNextLevel() const noexcept;
    [[nodiscard]] float getFacingAngleDegrees() const noexcept;
    [[nodiscard]] int getUpgradeCost() const noexcept;
    [[nodiscard]] TargetingMode getTargetingMode() const noexcept;
    [[nodiscard]] const char* getTargetingModeLabel() const noexcept;
    void cycleTargetingMode() noexcept;
    void addExperience(int amount) noexcept;
    virtual void upgrade();

protected:
    virtual bool peutCibler(const Enemy& enemy) const noexcept;

    // va chercher un ennemi vivant dans la portee de la tour.
    [[nodiscard]] std::shared_ptr<Enemy> trouverCible(std::vector<std::shared_ptr<Enemy>>& enemies) const;
    void tirerProjectile(
        std::vector<std::unique_ptr<Projectile>>& projectiles,
        const std::shared_ptr<Enemy>& cible,
        float seuilCollision = 10.0f) const;
    void orienterVersCible(const Enemy& enemy, float deltaTime) noexcept;

    //logic du cooldown entre deux attaques.
    void avancerCooldown(float deltaTime) noexcept;
    [[nodiscard]] bool cooldownPret() const noexcept;
    void resetCooldown() noexcept;

private:
    float x_ = 0.0f;
    float y_ = 0.0f;
    TowerStats stats_{};
    SDL_Color couleur_{0, 0, 255, 255};

    // tps  depuis derniere attaque.
    float tempsDepuisDerniereAttaque_ = 0.0f;
    int level_ = 1;
    int experience_ = 0;
    int experienceToNextLevel_ = 40;
    // Angle courant de la tour, en degres. SDL_RenderCopyEx attend aussi des degres.
    float angle_ = 0.0f;
    TargetingMode targetingMode_ = TargetingMode::Nearest;

    [[nodiscard]] float intervalleAttaqueSecondes() const noexcept;
    void appliquerBonusNiveau(float multiplicateurDegats, float multiplicateurPortee, float multiplicateurAttackSpeed, float multiplicateurProjectileSpeed) noexcept;
    void appliquerBonusPalierSiNecessaire() noexcept;
    static bool estPalierMajeur(int level) noexcept;
    static float normaliserAngle(float angleDegrees) noexcept;
    static float differenceAngleSignee(float fromDegrees, float toDegrees) noexcept;
};
