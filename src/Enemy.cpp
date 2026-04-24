#include "Enemy.h"

#include <algorithm>
#include <cmath>

namespace {
constexpr float DUREE_EXPLOSION_SECONDES = 0.3f;
} // namespace

Enemy::Enemy(
    float vitessePixelsParSeconde,
    int pointsDeVie,
    int reward,
    bool isFlying,
    float damageTakenMultiplier)
    : vitessePixelsParSeconde_(vitessePixelsParSeconde),
      hp_(std::max(1, pointsDeVie)),
      maxHp_(std::max(1, pointsDeVie)),
      reward_(std::max(0, reward)),
      isFlying_(isFlying),
      damageTakenMultiplier_(std::clamp(damageTakenMultiplier, 0.1f, 1.0f)) {}

void Enemy::setChemin(const std::vector<std::pair<int, int>>& chemin, int tailleCase) {
    chemin_ = chemin;
    tailleCase_ = tailleCase;

    if (chemin_.empty()) {
        x_ = 0.0f;
        y_ = 0.0f;
        indexChemin_ = 0;
        return;
    }

    // On place l'ennemi au centre de la case de depart.
    x_ = centreCaseX(chemin_[0].first, tailleCase_);
    y_ = centreCaseY(chemin_[0].second, tailleCase_);

    // Si le chemin a au moins 2 cases, la prochaine cible est la case d'index 1.
    indexChemin_ = (chemin_.size() > 1U) ? 1U : chemin_.size();
}

void Enemy::update(float deltaTime) {
    if (deltaTime <= 0.0f || !estActif()) {
        return;
    }

    if (state_ == EnemyState::Dead) {
        return;
    }

    if (state_ == EnemyState::Exploding) {
        // Timer d'explosion incremente avec deltaTime.
        explosionTimer_ += deltaTime;
        if (explosionTimer_ >= DUREE_EXPLOSION_SECONDES) {
            state_ = EnemyState::Dead;
        }
        return;
    }

    if (estArrive() || !estVivant()) {
        return;
    }

    if (slowTimerSeconds_ > 0.0f) {
        slowTimerSeconds_ = std::max(0.0f, slowTimerSeconds_ - deltaTime);
        if (slowTimerSeconds_ <= 0.0f) {
            slowMultiplier_ = 1.0f;
        }
    }

    // On peut traverser plusieurs cases sur une seule frame si deltaTime est grand.
    const float vitesseActuelle = vitessePixelsParSeconde_ * slowMultiplier_;
    float distanceRestante = vitesseActuelle * deltaTime;

    while (distanceRestante > 0.0f && !estArrive()) {
        const auto [colonneCible, ligneCible] = chemin_[indexChemin_];

        const float cibleX = centreCaseX(colonneCible, tailleCase_);
        const float cibleY = centreCaseY(ligneCible, tailleCase_);

        const float dx = cibleX - x_;
        const float dy = cibleY - y_;
        const float distanceVersCible = std::sqrt((dx * dx) + (dy * dy));

        if (distanceVersCible <= 0.0001f) {
            ++indexChemin_;
            continue;
        }

        if (distanceRestante >= distanceVersCible) {
            x_ = cibleX;
            y_ = cibleY;
            distanceRestante -= distanceVersCible;
            ++indexChemin_;
        } else {
            const float directionX = dx / distanceVersCible;
            const float directionY = dy / distanceVersCible;

            x_ += directionX * distanceRestante;
            y_ += directionY * distanceRestante;
            distanceRestante = 0.0f;
        }
    }
}

void Enemy::subirDegats(int degats) noexcept {
    if (degats <= 0 || state_ != EnemyState::Alive) {
        return;
    }

    const int degatsEffectifs = std::max(
        1,
        static_cast<int>(std::round(static_cast<float>(degats) * damageTakenMultiplier_)));
    hp_ = std::max(0, hp_ - degatsEffectifs);

    if (hp_ <= 0) {
        hp_ = 0;
        state_ = EnemyState::Exploding;
        explosionTimer_ = 0.0f;
    }
}

float Enemy::getX() const noexcept {
    return x_;
}

float Enemy::getY() const noexcept {
    return y_;
}

float Enemy::getVitesse() const noexcept {
    return vitessePixelsParSeconde_;
}

int Enemy::getPointsDeVie() const noexcept {
    return hp_;
}

int Enemy::getPointsDeVieMax() const noexcept {
    return maxHp_;
}

int Enemy::getReward() const noexcept {
    return reward_;
}

bool Enemy::estVolant() const noexcept {
    return isFlying_;
}

float Enemy::getDamageTakenMultiplier() const noexcept {
    return damageTakenMultiplier_;
}

float Enemy::getRatioVie() const noexcept {
    if (maxHp_ <= 0) {
        return 0.0f;
    }
    return static_cast<float>(hp_) / static_cast<float>(maxHp_);
}

EnemyState Enemy::getState() const noexcept {
    return state_;
}

std::size_t Enemy::getIndexChemin() const noexcept {
    return indexChemin_;
}

bool Enemy::estActif() const noexcept {
    return !chemin_.empty();
}

bool Enemy::estArrive() const noexcept {
    return indexChemin_ >= chemin_.size();
}

bool Enemy::estVivant() const noexcept {
    return state_ == EnemyState::Alive && hp_ > 0;
}

bool Enemy::estEnExplosion() const noexcept {
    return state_ == EnemyState::Exploding;
}

bool Enemy::estMort() const noexcept {
    return state_ == EnemyState::Dead;
}

float Enemy::getExplosionTimer() const noexcept {
    return explosionTimer_;
}

bool Enemy::explosionTerminee() const noexcept {
    return state_ == EnemyState::Dead;
}

bool Enemy::estRecompenseDonnee() const noexcept {
    return recompenseDonnee_;
}

void Enemy::marquerRecompenseDonnee() noexcept {
    recompenseDonnee_ = true;
}

void Enemy::marquerCommeMort() noexcept {
    hp_ = 0;
    state_ = EnemyState::Dead;
    explosionTimer_ = DUREE_EXPLOSION_SECONDES;
    slowMultiplier_ = 1.0f;
    slowTimerSeconds_ = 0.0f;
}

void Enemy::appliquerRalentissement(float multiplicateurVitesse, float dureeSecondes) noexcept {
    if (state_ != EnemyState::Alive || dureeSecondes <= 0.0f) {
        return;
    }

    const float multiplicateurNormalise = std::clamp(multiplicateurVitesse, 0.1f, 1.0f);
    slowMultiplier_ = std::min(slowMultiplier_, multiplicateurNormalise);
    slowTimerSeconds_ = std::max(slowTimerSeconds_, dureeSecondes);
}

float Enemy::centreCaseX(int colonne, int tailleCase) noexcept {
    return (static_cast<float>(colonne) + 0.5f) * static_cast<float>(tailleCase);
}

float Enemy::centreCaseY(int ligne, int tailleCase) noexcept {
    return (static_cast<float>(ligne) + 0.5f) * static_cast<float>(tailleCase);
}
