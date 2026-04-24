#pragma once

#include "Enemy.h"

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
        std::vector<std::unique_ptr<Enemy>>& enemies,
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
    virtual void upgrade();

protected:
    virtual bool peutCibler(const Enemy& enemy) const noexcept;

    // va chercher un ennemi vivant dans la portee de la tour.
    [[nodiscard]] Enemy* trouverCible(std::vector<std::unique_ptr<Enemy>>& enemies) const;
    void tirerProjectile(std::vector<std::unique_ptr<Projectile>>& projectiles, Enemy* cible, float seuilCollision = 10.0f) const;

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

    [[nodiscard]] float intervalleAttaqueSecondes() const noexcept;
};
