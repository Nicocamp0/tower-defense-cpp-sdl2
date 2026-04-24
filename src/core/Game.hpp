#pragma once

#include "towers/BasicTower.h"
#include "core/Map.h"
#include "projectiles/Projectile.h"
#include "towers/Tower.h"

#include <SDL2/SDL.h>

#include <array>
#include <memory>
#include <random>
#include <string>
#include <utility>
#include <vector>
/*
Dans ce fichier, on définit la classe Game qui gère l'ensemble de la logique du jeu, y compris :
- l'initialisation de la fenêtre et du rendu avec SDL
- la boucle principale du jeu qui traite les événements, 
  met à jour l'état du jeu et rend les éléments à l'écran
- la gestion des niveaux, des vagues d'ennemis, des tours, des projectiles, 
  de l'argent du joueur, de la santé de la base, et des transitions de fin de partie.
On y trouve également des fonctions utilitaires pour le rendu de l'interface utilisateur, 
la gestion des entrées, et le calcul des positions et des zones d'interaction.    
*/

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
    [[nodiscard]] bool handleInput(const SDL_KeyboardEvent& keyEvent);
    void update(float deltaTime);
    void render();
    void loadLevel(int level);
    void lancerVagueSuivante();
    void essayerSpawnEnnemi();
    void terminerPartie(GameState nouvelEtat);
    void mettreAJourTimerNiveau(float deltaTime);
    void mettreAJourVagues(float deltaTime);
    void mettreAJourEnnemis(float deltaTime);
    void appliquerDegatsBaseSurArrivees();
    void mettreAJourToursEtProjectiles(float deltaTime);
    void nettoyerProjectilesInactifs();
    void nettoyerEnnemisMortsEtRecompenses();
    [[nodiscard]] bool verifierTransitionsFinPartie();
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
    void renderGrilleEtSelection(int origineX, int origineY, int nbColonnes, int nbLignes);
    void renderPreviewPlacement(int origineX, int origineY);
    void renderTours(int origineX, int origineY);
    void renderEnnemis(int origineX, int origineY);
    void renderProjectiles(int origineX, int origineY);
    void renderHudSuperieur(int largeurFenetre, const SDL_Rect& zoneShop);
    void renderMessagePlacementInitial(int largeurFenetre, const SDL_Rect& zoneShop);
    void renderMessageStatut(int largeurFenetre, const SDL_Rect& zoneShop);
    void renderShop(const SDL_Rect& zoneShop);
    void renderOverlayFinPartie(int largeurFenetre, int hauteurFenetre);
    void renderOverlayPause(int largeurFenetre, int hauteurFenetre);
    void afficherMessageStatut(const std::string& message, float dureeSecondes = 1.6f);
    void mettreAJourMessageStatut(float deltaTime);

    WindowPtr window_{};
    RendererPtr renderer_{};
    Map map_{};
    std::vector<std::pair<int, int>> cheminEnnemis_{};
    std::vector<std::shared_ptr<Enemy>> enemies_{};
    std::vector<std::unique_ptr<Projectile>> projectiles_{};
    std::vector<std::unique_ptr<Tower>> towers_{};
    std::mt19937 randomGenerator_{std::random_device{}()};
    int money_ = 0;
    bool modePlacementTour_ = false;
    bool isPaused_ = false;
    TowerType selectedTowerType_ = TowerType::Basic;
    int selectedTowerIndex_ = -1;
    bool sourisConnue_ = false;
    int sourisX_ = 0;
    int sourisY_ = 0;
    std::string messageStatut_{};
    float messageStatutTimer_ = 0.0f;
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
    float timeBetweenWaves_ = 5.0f;
    float waveTimer_ = 0.0f;
    float levelHpMultiplier_ = 1.0f;
    float levelSpeedMultiplier_ = 1.0f;
    int enemiesSpawnedInWave_ = 0;
    bool waveEnCours_ = false;
    bool initialized_ = false;
    int ColonnecarteSelec_ = 0;
    int LignecarteSelec_ = 0;
};
