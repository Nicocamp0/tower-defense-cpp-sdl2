#pragma once

#include "BasicTower.h"
#include "Map.h"
#include "Projectile.h"
#include "Tower.h"

#include <SDL2/SDL.h>

#include <array>
#include <memory>
#include <random>
#include <string>
#include <utility>
#include <vector>

enum class GameState {
    Playing,
    Success,
    Failed,
    Completed
};

enum class TowerType {
    Basic,
    Sniper,
    Cannon,
    Freezing,
    Antiair
};

class Game {
public:
    Game() = default;
    ~Game() = default;

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    Game(Game&&) = delete;
    Game& operator=(Game&&) = delete;

    bool initialize(const std::string& title, int width, int height);
    void run();

private:
    struct SDLWindowDeleter {
        void operator()(SDL_Window* window) const noexcept {
            if (window != nullptr) {
                SDL_DestroyWindow(window);
            }
        }
    };

    struct SDLRendererDeleter {
        void operator()(SDL_Renderer* renderer) const noexcept {
            if (renderer != nullptr) {
                SDL_DestroyRenderer(renderer);
            }
        }
    };

    using WindowPtr = std::unique_ptr<SDL_Window, SDLWindowDeleter>;
    using RendererPtr = std::unique_ptr<SDL_Renderer, SDLRendererDeleter>;

    bool processEvents();
    void update(float deltaTime);
    void render();
    void loadLevel(int level);
    void lancerVagueSuivante();
    void essayerSpawnEnnemi();
    void terminerPartie(GameState nouvelEtat);
    void PlacementTrouSouris(int sourisX, int sourisY);
    void PlacementTrouClavier();
    int caseContientTour(int colonne, int ligne) const;
    [[nodiscard]] SDL_Rect calculerZoneShop() const;
    [[nodiscard]] std::array<SDL_Rect, 5> calculerCasesAchatTours() const;
    [[nodiscard]] SDL_Rect calculerBoutonUpgrade() const;
    [[nodiscard]] bool pointDansRectangle(int x, int y, const SDL_Rect& rectangle) const;
    [[nodiscard]] bool convertirSourisEnCase(int sourisX, int sourisY, int& colonne, int& ligne) const;
    [[nodiscard]] bool caseBuildableLibre(int colonne, int ligne) const;
    [[nodiscard]] int indexTourDepuisPointEcran(int sourisX, int sourisY) const;

    WindowPtr window_{};
    RendererPtr renderer_{};
    Map map_{};
    std::vector<std::pair<int, int>> cheminEnnemis_{};
    std::vector<std::unique_ptr<Enemy>> enemies_{};
    std::vector<std::unique_ptr<Projectile>> projectiles_{};
    std::vector<std::unique_ptr<Tower>> towers_{};
    std::mt19937 randomGenerator_{std::random_device{}()};
    int money_ = 0;
    bool modePlacementTour_ = false;
    bool modePause_ = false;
    TowerType towerTypeSelectionnee_ = TowerType::Basic;
    int selectedTowerIndex_ = -1;
    bool sourisConnue_ = false;
    int sourisX_ = 0;
    int sourisY_ = 0;
    int baseHealth_ = 20;
    GameState gameState_ = GameState::Playing;
    int currentLevel_ = 1;
    float levelTimerSeconds_ = 120.0f;
    int enemiesKilled_ = 0;
    int enemiesToKillObjective_ = 10;
    int ennemisParVagueBase_ = 10;
    int ennemisParVagueIncrement_ = 2;
    int currentWave_ = 0;
    int enemiesToSpawn_ = 0;
    float spawnTimer_ = 0.0f;
    float spawnIntervalSeconds_ = 1.0f;
    float levelHpMultiplier_ = 1.0f;
    float levelSpeedMultiplier_ = 1.0f;
    int enemiesSpawnedInWave_ = 0;
    bool waveEnCours_ = false;
    bool waveCompleteAffichee_ = false;
    bool initialized_ = false;
    int ColonnecarteSelec_ = 0;
    int LignecarteSelec_ = 0;
};
