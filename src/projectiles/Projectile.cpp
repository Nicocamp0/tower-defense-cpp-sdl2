#include "Projectile.h"

#include "enemies/Enemy.h"

#include <cmath>
/*
Projectile représente un projectile lancé par une tour pour attaquer un ennemi.
Il gère la position du projectile, sa vitesse, les dégâts qu'il inflige, 
et la logique de collision avec sa cible. 
Lorsqu'un projectile est mis à jour, il se déplace vers sa cible en fonction de sa vitesse
 et du temps écoulé, et vérifie s'il a atteint sa cible ou si la cible est toujours valide. 
Si le projectile atteint sa cible, il inflige des dégâts à l'ennemi et se désactive. 
Si la cible disparaît ou n'est plus vivante avant que le projectile ne l'atteigne, le projectile se désactive également. 
Cette classe est essentielle pour la mécanique de combat du jeu, permettant aux tours d'attaquer les ennemis de manière dynamique et interactive.
*/

Projectile::Projectile(float x, float y, float vitessePixelsParSeconde, std::weak_ptr<Enemy> cible, int damage, float seuilCollision)
    : x_(x),
      y_(y),
      vitessePixelsParSeconde_(vitessePixelsParSeconde),
      cible_(std::move(cible)),
      damage_(damage),
      seuilCollision_(seuilCollision) {}

void Projectile::update(float deltaTime) {
    if (!actif_ || deltaTime <= 0.0f) {
        return;
    }

    const std::shared_ptr<Enemy> cible = cible_.lock();
    if (!cible || cible->getState() != EnemyState::Alive || cible->estArrive()) {
        //si notre cible disparait on depop le projectile
        actif_ = false;
        return;
    }

    const float cibleX = cible->getX();
    const float cibleY = cible->getY();

    const float dx = cibleX - x_;
    const float dy = cibleY - y_;
    const float distance = std::sqrt((dx * dx) + (dy * dy));

    if (distance <= seuilCollision_) {
        cible->subirDegats(damage_);
        actif_ = false;
        return;
    }

    const float distanceMax = vitessePixelsParSeconde_ * deltaTime;
    if (distanceMax >= distance) {
        //cible atteinte pdt la frame
        x_ = cibleX;
        y_ = cibleY;
        cible->subirDegats(damage_);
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

std::shared_ptr<Enemy> Projectile::getCible() const noexcept {
    return cible_.lock();
}

void Projectile::desactiver() noexcept {
    actif_ = false;
}
