#pragma once

#include <memory>

class Enemy;

class Projectile {
public:
    Projectile(float x, float y, float vitessePixelsParSeconde, std::weak_ptr<Enemy> cible, int damage, float seuilCollision = 8.0f);

    void update(float deltaTime);

     float getX() const noexcept;
     float getY() const noexcept;
     float getVitesse() const noexcept;
     int getDamage() const noexcept;
     bool estActif() const noexcept;
     std::shared_ptr<Enemy> getCible() const noexcept;
    void desactiver() noexcept;

private:
    float x_ = 0.0f;
    float y_ = 0.0f;

    float vitessePixelsParSeconde_ = 300.0f;

    std::weak_ptr<Enemy> cible_{};

    int damage_ = 0;         

    float seuilCollision_ = 8.0f;

    bool actif_ = true;
};
