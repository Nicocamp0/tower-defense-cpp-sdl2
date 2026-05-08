#pragma once

#include <cstddef>
#include <utility>
#include <vector>

struct SDL_Renderer;

enum class EnemyState {
    Alive,
    Exploding,
    Dead
};

class Enemy {
public:
    Enemy(
        float vitessePixelsParSeconde,
        int pointsDeVie,
        int reward,
        bool isFlying = false,
        float damageTakenMultiplier = 1.0f);
    virtual ~Enemy() = default;

    Enemy(const Enemy&) = delete;
    Enemy& operator=(const Enemy&) = delete;
    Enemy(Enemy&&) = delete;
    Enemy& operator=(Enemy&&) = delete;

    void setChemin(const std::vector<std::pair<int, int>>& chemin, int tailleCase);
    void update(float deltaTime);
    void subirDegats(int degats) noexcept;
    virtual void renderAlive(SDL_Renderer* renderer, int x, int y, int taille) const = 0;

     float getX() const noexcept;
     float getY() const noexcept;
     float getVitesse() const noexcept;
     int getPointsDeVie() const noexcept;
     int getPointsDeVieMax() const noexcept;
     int getReward() const noexcept;
     bool estVolant() const noexcept;
     float getDamageTakenMultiplier() const noexcept;
     float getRatioVie() const noexcept;
     EnemyState getState() const noexcept;
     std::size_t getIndexChemin() const noexcept;
     bool estActif() const noexcept;
     bool estArrive() const noexcept;
     bool estVivant() const noexcept;
     bool estEnExplosion() const noexcept;
     bool estMort() const noexcept;
     float getFacingAngleDegrees() const noexcept;
     float getExplosionTimer() const noexcept;
     bool explosionTerminee() const noexcept;
     bool estRecompenseDonnee() const noexcept;
    void marquerRecompenseDonnee() noexcept;
    void marquerCommeMort() noexcept;
    void appliquerRalentissement(float multiplicateurVitesse, float dureeSecondes) noexcept;

protected:
     static float centreCaseX(int colonne, int tailleCase) noexcept;
     static float centreCaseY(int ligne, int tailleCase) noexcept;

private:
    float x_ = 0.0f;
    float y_ = 0.0f;
    float vitessePixelsParSeconde_ = 120.0f;
    int hp_ = 100;
    int maxHp_ = 100;
    int reward_ = 0;
    bool isFlying_ = false;
    float damageTakenMultiplier_ = 1.0f;
    EnemyState state_ = EnemyState::Alive;
    float explosionTimer_ = 0.0f;
    float facingAngleDegrees_ = 0.0f;
    float slowMultiplier_ = 1.0f;
    float slowTimerSeconds_ = 0.0f;
    bool recompenseDonnee_ = false;
    int tailleCase_ = 40;

    //prochaine case cible sur  le chemin.
    std::size_t indexChemin_ = 0;

    std::vector<std::pair<int, int>> chemin_{};
};
