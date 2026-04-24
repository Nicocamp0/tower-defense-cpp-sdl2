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

    [[nodiscard]] float getX() const noexcept;
    [[nodiscard]] float getY() const noexcept;
    [[nodiscard]] float getVitesse() const noexcept;
    [[nodiscard]] int getPointsDeVie() const noexcept;
    [[nodiscard]] int getPointsDeVieMax() const noexcept;
    [[nodiscard]] int getReward() const noexcept;
    [[nodiscard]] bool estVolant() const noexcept;
    [[nodiscard]] float getDamageTakenMultiplier() const noexcept;
    [[nodiscard]] float getRatioVie() const noexcept;
    [[nodiscard]] EnemyState getState() const noexcept;
    [[nodiscard]] std::size_t getIndexChemin() const noexcept;
    [[nodiscard]] bool estActif() const noexcept;
    [[nodiscard]] bool estArrive() const noexcept;
    [[nodiscard]] bool estVivant() const noexcept;
    [[nodiscard]] bool estEnExplosion() const noexcept;
    [[nodiscard]] bool estMort() const noexcept;
    [[nodiscard]] float getFacingAngleDegrees() const noexcept;
    [[nodiscard]] float getExplosionTimer() const noexcept;
    [[nodiscard]] bool explosionTerminee() const noexcept;
    [[nodiscard]] bool estRecompenseDonnee() const noexcept;
    void marquerRecompenseDonnee() noexcept;
    void marquerCommeMort() noexcept;
    void appliquerRalentissement(float multiplicateurVitesse, float dureeSecondes) noexcept;

protected:
    [[nodiscard]] static float centreCaseX(int colonne, int tailleCase) noexcept;
    [[nodiscard]] static float centreCaseY(int ligne, int tailleCase) noexcept;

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
