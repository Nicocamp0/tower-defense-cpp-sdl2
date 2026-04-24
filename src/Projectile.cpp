#include "Projectile.h"

#include "Enemy.h"

#include <cmath>

Projectile::Projectile(float x, float y, float vitessePixelsParSeconde, Enemy* cible, int damage, float seuilCollision)
    : x_(x),
      y_(y),
      vitessePixelsParSeconde_(vitessePixelsParSeconde),
      cible_(cible),
      damage_(damage),
      seuilCollision_(seuilCollision) {}

void Projectile::update(float deltaTime) {
    if (!actif_ || deltaTime <= 0.0f) {
        return;
    }

    if (cible_ == nullptr || cible_->getState() != EnemyState::Alive || cible_->estArrive()) {
        //si notre cible disparait on depop le projectile
        actif_ = false;
        return;
    }

    const float cibleX = cible_->getX();
    const float cibleY = cible_->getY();

    const float dx = cibleX - x_;
    const float dy = cibleY - y_;
    const float distance = std::sqrt((dx * dx) + (dy * dy));

    if (distance <= seuilCollision_) {
        cible_->subirDegats(damage_);
        actif_ = false;
        return;
    }

    const float distanceMax = vitessePixelsParSeconde_ * deltaTime;
    if (distanceMax >= distance) {
        //cible atteinte pdt la frame
        x_ = cibleX;
        y_ = cibleY;
        cible_->subirDegats(damage_);
        actif_ = false;
        return;
    }
    
    //normalisation
    const float directionX = dx / distance;
    const float directionY = dy / distance;

    x_ += directionX * distanceMax;
    y_ += directionY * distanceMax;
}

float Projectile::getX() const noexcept {
    return x_;
}

float Projectile::getY() const noexcept {
    return y_;
}

float Projectile::getVitesse() const noexcept {
    return vitessePixelsParSeconde_;
}

int Projectile::getDamage() const noexcept {
    return damage_;
}

bool Projectile::estActif() const noexcept {
    return actif_;
}

Enemy* Projectile::getCible() const noexcept {
    return cible_;
}

void Projectile::desactiver() noexcept {
    actif_ = false;
}
