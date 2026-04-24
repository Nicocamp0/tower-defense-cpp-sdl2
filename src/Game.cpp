#include "Game.hpp"

#include "ArmoredEnemy.h"
#include "FastEnemy.h"
#include "HeliEnemy.h"
#include "JetEnemy.h"
#include "RegularEnemy.h"
#include "StrongEnemy.h"
#include "AntiairTower.h"
#include "CannonTower.h"
#include "FreezingTower.h"
#include "SniperTower.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <string>

namespace {

constexpr int TAILLE_CASE = 40;
constexpr int TAILLE_ENNEMI = 24;
constexpr int TAILLE_TOUR = 26;
constexpr int TAILLE_PROJECTILE = 8;
constexpr int LARGEUR_BARRE_VIE = 30;
constexpr int HAUTEUR_BARRE_VIE = 4;
constexpr float DUREE_EXPLOSION_SECONDES = 0.3f;
constexpr int ENNEMIS_PAR_VAGUE_BASE = 10;
constexpr float INTERVALLE_SPAWN_SECONDES = 1.0f;
constexpr float VITESSE_ENNEMI_BASE = 140.0f;
constexpr int REGULAR_ENEMY_HP_BASE = 54;
constexpr int FAST_ENEMY_HP_BASE = 24;
constexpr int STRONG_ENEMY_HP_BASE = 110;
constexpr int ARMORED_ENEMY_HP_BASE = 95;
constexpr int HELI_ENEMY_HP_BASE = 70;
constexpr int JET_ENEMY_HP_BASE = 45;
constexpr int REGULAR_ENEMY_REWARD = 10;
constexpr int FAST_ENEMY_REWARD = 12;
constexpr int STRONG_ENEMY_REWARD = 20;
constexpr int ARMORED_ENEMY_REWARD = 22;
constexpr int HELI_ENEMY_REWARD = 18;
constexpr int JET_ENEMY_REWARD = 20;
constexpr float MULTIPLICATEUR_HP_PAR_VAGUE = 0.10f;
constexpr float MULTIPLICATEUR_VITESSE_PAR_VAGUE = 0.03f;
constexpr float PORTEE_TOUR_BASE = 150.0f;
constexpr int DEGATS_TOUR_BASE = 20;
constexpr float ATTACK_SPEED_TOUR_BASE = 2.0f; // tirs/seconde
constexpr float ROTATION_TOUR_BASE = 120.0f;
constexpr float PROJECTILE_SPEED_TOUR_BASE = 340.0f;
constexpr TowerStats STATS_TOUR_BASE{
    PORTEE_TOUR_BASE,
    DEGATS_TOUR_BASE,
    ATTACK_SPEED_TOUR_BASE,
    ROTATION_TOUR_BASE,
    PROJECTILE_SPEED_TOUR_BASE};
constexpr TowerStats STATS_TOUR_SNIPER{260.0f, 85, 0.74f, 55.0f, 620.0f};
constexpr TowerStats STATS_TOUR_CANNON{140.0f, 125, 0.62f, 45.0f, 250.0f};
constexpr TowerStats STATS_TOUR_FREEZING{145.0f, 12, 1.05f, 85.0f, 300.0f};
constexpr TowerStats STATS_TOUR_ANTIAIR{200.0f, 45, 1.82f, 95.0f, 420.0f};
constexpr int COUT_TOUR_BASIC = 40;
constexpr int COUT_TOUR_SNIPER = 60;
constexpr int COUT_TOUR_CANNON = 80;
constexpr int COUT_TOUR_FREEZING = 100;
constexpr int COUT_TOUR_ANTIAIR = 120;
constexpr int COUT_UPGRADE_TOUR = 50;
constexpr int SHOP_MARGE = 16;
constexpr int SHOP_LARGEUR = 250;
constexpr int SHOP_HAUTEUR = 290;
constexpr int SHOP_CASE_OFFSET_X = 10;
constexpr int SHOP_CASE_OFFSET_Y = 34;
constexpr int SHOP_CASE_LARGEUR = SHOP_LARGEUR - (2 * SHOP_CASE_OFFSET_X);
constexpr int SHOP_CASE_HAUTEUR = 30;
constexpr int SHOP_CASE_ESPACEMENT_Y = 6;
constexpr int NOMBRE_TOURS_SHOP = 5;
constexpr int SHOP_INFO_OFFSET_Y = SHOP_CASE_OFFSET_Y
                                   + (NOMBRE_TOURS_SHOP * SHOP_CASE_HAUTEUR)
                                   + ((NOMBRE_TOURS_SHOP - 1) * SHOP_CASE_ESPACEMENT_Y)
                                   + 14;
constexpr int SHOP_BOUTON_UPGRADE_OFFSET_Y = SHOP_INFO_OFFSET_Y + 24;
constexpr int SHOP_BOUTON_UPGRADE_HAUTEUR = 28;
constexpr float DUREE_NIVEAU_1_SECONDES = 120.0f;
constexpr int OBJECTIF_KILLS_NIVEAU_1 = 10;
constexpr int OBJECTIF_KILLS_NIVEAU_2 = 20;
constexpr int OBJECTIF_KILLS_NIVEAU_3 = 30;
constexpr int OBJECTIF_KILLS_NIVEAU_4 = 40;
constexpr int NOMBRE_MAX_NIVEAUX = 4;
constexpr int BASE_HEALTH_PAR_NIVEAU = 20;

int largeurTextePixel(const std::string& texte, int echelle);
void dessinerTextePixel(SDL_Renderer* renderer, const std::string& texte, int x, int y, int echelle, SDL_Color couleur);

struct LevelConfig {
    float timerSeconds = DUREE_NIVEAU_1_SECONDES;
    int targetKills = OBJECTIF_KILLS_NIVEAU_1;
    int ennemisParVagueBase = ENNEMIS_PAR_VAGUE_BASE;
    int ennemisParVagueIncrement = 2;
    float spawnIntervalSeconds = INTERVALLE_SPAWN_SECONDES;
    float hpMultiplier = 1.0f;
    float speedMultiplier = 1.0f;
    std::pair<int, int> tourInitialeCase{6, 2};
    std::string mapFile;
};

using TowerFactoryFn = std::unique_ptr<Tower> (*)(float x, float y, const TowerStats& stats, SDL_Color color);

std::unique_ptr<Tower> creerBasicTower(float x, float y, const TowerStats& stats, SDL_Color color) {
    return std::make_unique<BasicTower>(x, y, stats,color);
}

std::unique_ptr<Tower> creerSniperTower(float x, float y, const TowerStats& stats, SDL_Color color) {
    return std::make_unique<SniperTower>(x, y, stats ,color);
}

std::unique_ptr<Tower> creerCannonTower(float x, float y, const TowerStats& stats, SDL_Color color) {
    return std::make_unique<CannonTower>(x, y, stats,color);
}

std::unique_ptr<Tower> creerFreezingTower(float x, float y, const TowerStats& stats, SDL_Color color) {
    return std::make_unique<FreezingTower>(x, y, stats ,color);
}

std::unique_ptr<Tower> creerAntiairTower(float x, float y, const TowerStats& stats, SDL_Color color) {
    return std::make_unique<AntiairTower>(x, y, stats,color);
}

struct TowerShopEntry {
    TowerType type = TowerType::Basic;
    const char* label = "BASIC";
    int cost = COUT_TOUR_BASIC;
    TowerStats stats{};
    SDL_Color iconColor{52, 122, 235, 255};
    TowerFactoryFn factory = creerBasicTower;
};

const std::array<TowerShopEntry, NOMBRE_TOURS_SHOP>& catalogueTours() {
    static const std::array<TowerShopEntry, NOMBRE_TOURS_SHOP> entries{
        TowerShopEntry{TowerType::Basic, "BASIC", COUT_TOUR_BASIC, STATS_TOUR_BASE, SDL_Color{52, 122, 235, 255}, creerBasicTower},
        TowerShopEntry{TowerType::Sniper, "SNIPER", COUT_TOUR_SNIPER, STATS_TOUR_SNIPER, SDL_Color{80, 190, 100, 255}, creerSniperTower},
        TowerShopEntry{TowerType::Cannon, "CANNON", COUT_TOUR_CANNON, STATS_TOUR_CANNON, SDL_Color{225, 74, 63, 255}, creerCannonTower},
        TowerShopEntry{TowerType::Freezing, "FREEZING", COUT_TOUR_FREEZING, STATS_TOUR_FREEZING, SDL_Color{79, 167, 255, 255}, creerFreezingTower},
        TowerShopEntry{TowerType::Antiair, "ANTIAIR", COUT_TOUR_ANTIAIR, STATS_TOUR_ANTIAIR, SDL_Color{94, 210, 220, 255}, creerAntiairTower}};
    return entries;
}

const TowerShopEntry* trouverConfigTour(TowerType type) {
    for (const TowerShopEntry& entry : catalogueTours()) {
        if (entry.type == type) {
            return &entry;
        }
    }

    return nullptr;
}

LevelConfig construireConfigurationNiveau(int level) {
    LevelConfig config{};
    config.timerSeconds = DUREE_NIVEAU_1_SECONDES;

    switch (level) {
        case 1:
            config.targetKills = OBJECTIF_KILLS_NIVEAU_1;
            config.ennemisParVagueBase = ENNEMIS_PAR_VAGUE_BASE;
            config.ennemisParVagueIncrement = 2;
            config.spawnIntervalSeconds = INTERVALLE_SPAWN_SECONDES;
            config.hpMultiplier = 0.92f;
            config.speedMultiplier = 0.95f;
            config.mapFile="cartes/Level1.txt";
            config.tourInitialeCase = {6, 2};
            break;
        case 2:
            config.targetKills = OBJECTIF_KILLS_NIVEAU_2;
            config.ennemisParVagueBase = ENNEMIS_PAR_VAGUE_BASE + 10;
            config.ennemisParVagueIncrement = 4;
            config.spawnIntervalSeconds = 0.70f;
            config.hpMultiplier = 1.20f;
            config.speedMultiplier = 1.15f;
            config.mapFile="cartes/Level2.txt";
            config.tourInitialeCase = {8, 2};
            break;
        case 3:
            config.targetKills = OBJECTIF_KILLS_NIVEAU_3;
            config.ennemisParVagueBase = ENNEMIS_PAR_VAGUE_BASE + 14;
            config.ennemisParVagueIncrement = 5;
            config.spawnIntervalSeconds = 0.62f;
            config.hpMultiplier = 1.30f;
            config.speedMultiplier = 1.20f;
            config.mapFile="cartes/Level3.txt";
            config.tourInitialeCase = {8, 2};
            break;
        case 4:
            config.targetKills = OBJECTIF_KILLS_NIVEAU_4;
            config.ennemisParVagueBase = ENNEMIS_PAR_VAGUE_BASE + 18;
            config.ennemisParVagueIncrement = 6;
            config.spawnIntervalSeconds = 0.56f;
            config.hpMultiplier = 1.38f;
            config.speedMultiplier = 1.25f;
            config.mapFile="cartes/Level4.txt";
            config.tourInitialeCase = {8, 2};
            break;
        default:
            config.mapFile.clear();
            break;
    }

    return config;
}

using EnemyFactoryFn = std::unique_ptr<Enemy> (*)(float vitessePixelsParSeconde, int pointsDeVie, int reward);

std::unique_ptr<Enemy> creerRegularEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward) {
    return std::make_unique<RegularEnemy>(vitessePixelsParSeconde, pointsDeVie, reward);
}

std::unique_ptr<Enemy> creerFastEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward) {
    return std::make_unique<FastEnemy>(vitessePixelsParSeconde, pointsDeVie, reward);
}

std::unique_ptr<Enemy> creerStrongEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward) {
    return std::make_unique<StrongEnemy>(vitessePixelsParSeconde, pointsDeVie, reward);
}

std::unique_ptr<Enemy> creerArmoredEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward) {
    return std::make_unique<ArmoredEnemy>(vitessePixelsParSeconde, pointsDeVie, reward);
}

std::unique_ptr<Enemy> creerHeliEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward) {
    return std::make_unique<HeliEnemy>(vitessePixelsParSeconde, pointsDeVie, reward);
}

std::unique_ptr<Enemy> creerJetEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward) {
    return std::make_unique<JetEnemy>(vitessePixelsParSeconde, pointsDeVie, reward);
}

struct EnemyProfile {
    int baseHp = 40;
    float baseSpeed = VITESSE_ENNEMI_BASE;
    int reward = 10;
    EnemyFactoryFn factory = creerRegularEnemy;
};

const EnemyProfile& profilRegularEnemy() {
    static const EnemyProfile profile{
        REGULAR_ENEMY_HP_BASE,
        VITESSE_ENNEMI_BASE,
        REGULAR_ENEMY_REWARD,
        creerRegularEnemy};
    return profile;
}

const EnemyProfile& profilFastEnemy() {
    static const EnemyProfile profile{
        FAST_ENEMY_HP_BASE,
        VITESSE_ENNEMI_BASE * 1.35f,
        FAST_ENEMY_REWARD,
        creerFastEnemy};
    return profile;
}

const EnemyProfile& profilStrongEnemy() {
    static const EnemyProfile profile{
        STRONG_ENEMY_HP_BASE,
        VITESSE_ENNEMI_BASE * 0.82f,
        STRONG_ENEMY_REWARD,
        creerStrongEnemy};
    return profile;
}

const EnemyProfile& profilArmoredEnemy() {
    static const EnemyProfile profile{
        ARMORED_ENEMY_HP_BASE,
        VITESSE_ENNEMI_BASE * 0.95f,
        ARMORED_ENEMY_REWARD,
        creerArmoredEnemy};
    return profile;
}

const EnemyProfile& profilHeliEnemy() {
    static const EnemyProfile profile{
        HELI_ENEMY_HP_BASE,
        VITESSE_ENNEMI_BASE * 1.28f,
        HELI_ENEMY_REWARD,
        creerHeliEnemy};
    return profile;
}

const EnemyProfile& profilJetEnemy() {
    static const EnemyProfile profile{
        JET_ENEMY_HP_BASE,
        VITESSE_ENNEMI_BASE * 1.58f,
        JET_ENEMY_REWARD,
        creerJetEnemy};
    return profile;
}

const EnemyProfile& profilEnnemiPourSpawn(int currentLevel, int currentWave, int enemiesSpawnedInWave) {
    const EnemyProfile& regular = profilRegularEnemy();
    const EnemyProfile& fast = profilFastEnemy();
    const EnemyProfile& strong = profilStrongEnemy();
    const EnemyProfile& armored = profilArmoredEnemy();
    const EnemyProfile& heli = profilHeliEnemy();
    const EnemyProfile& jet = profilJetEnemy();

    if (currentLevel <= 1 || currentWave <= 0) {
        return regular;
    }

    if (currentLevel == 2) {
        // Niveau 2:
        // - vague 1: seulement des regulars
        // - vague 2: des regular + quelques fast
        // - vague 3 et + : combo de regular et de fast
        if (currentWave == 1) {
            return regular;
        }
        if (currentWave == 2) {
            return (enemiesSpawnedInWave % 3 == 2) ? fast : regular;
        }
        return (enemiesSpawnedInWave % 2 == 0) ? regular : fast;
    }

    if (currentLevel == 3) {
        if (currentWave <= 2) {
            return (enemiesSpawnedInWave % 3 == 0) ? fast : regular;
        }

        const int motif = enemiesSpawnedInWave % 8;
        if (motif == 7) {
            return armored;
        }
        if (motif == 5) {
            return strong;
        }
        if (motif == 3) {
            return fast;
        }
        return regular;
    }
    if (currentWave <= 2) {
        const int motif = enemiesSpawnedInWave % 6;
        if (motif == 5) {
            return heli;
        }
        if (motif == 3) {
            return strong;
        }
        return (motif % 2 == 0) ? regular : fast;
    }

    const int motif = enemiesSpawnedInWave % 10;
    if (motif == 9) {
        return jet;
    }
    if (motif == 7) {
        return heli;
    }
    if (motif == 5) {
        return armored;
    }
    if (motif == 3) {
        return strong;
    }
    return (motif % 2 == 0) ? regular : fast;
}

SDL_Color couleurPourType(TileType type) {
    switch (type) {
        case TileType::Wall:
            return SDL_Color{28, 28, 35, 255};
        case TileType::Path:
            return SDL_Color{218, 165, 32, 255};
        case TileType::Start:
            return SDL_Color{52, 199, 89, 255};
        case TileType::End:
            return SDL_Color{255, 69, 58, 255};
        case TileType::Buildable:
            return SDL_Color{64, 156, 255, 255};
    }

    return SDL_Color{255, 255, 255, 255};
}

SDL_Color couleurPourBarreDeVie(float ratio) {
    if (ratio > 0.6f) {
        return SDL_Color{52, 199, 89, 255};
    }
    if (ratio >= 0.3f) {
        return SDL_Color{255, 159, 10, 255};
    }
    return SDL_Color{255, 69, 58, 255};
}

void dessinerRectanglePlein(SDL_Renderer* renderer, int x, int y, int largeur, int hauteur, SDL_Color couleur) {
    if (largeur <= 0 || hauteur <= 0) {
        return;
    }

    SDL_SetRenderDrawColor(renderer, couleur.r, couleur.g, couleur.b, couleur.a);
    SDL_Rect rectangle{x, y, largeur, hauteur};
    SDL_RenderFillRect(renderer, &rectangle);
}

void dessinerCoeur(SDL_Renderer* renderer, int x, int y, int echelle) {
    static constexpr std::array<const char*, 6> motif{
        "01100110",
        "11111111",
        "11111111",
        "01111110",
        "00111100",
        "00011000"};

    SDL_Color rouge{220, 38, 38, 255};
    for (int ligne = 0; ligne < static_cast<int>(motif.size()); ++ligne) {
        const char* ligneMotif = motif[static_cast<std::size_t>(ligne)];
        for (int colonne = 0; ligneMotif[colonne] != '\0'; ++colonne) {
            if (ligneMotif[colonne] == '1') {
                dessinerRectanglePlein(
                    renderer,
                    x + (colonne * echelle),
                    y + (ligne * echelle),
                    echelle,
                    echelle,
                    rouge);
            }
        }
    }
}

void dessinerChiffre7Segments(SDL_Renderer* renderer, int chiffre, int x, int y, int echelle, SDL_Color couleur) {
    static constexpr std::array<unsigned char, 10> masques{
        0x3F, // 0: a b c d e f
        0x06, // 1: b c
        0x5B, // 2: a b g e d
        0x4F, // 3: a b c d g
        0x66, // 4: f g b c
        0x6D, // 5: a f g c d
        0x7D, // 6: a f e d c g
        0x07, // 7: a b c
        0x7F, // 8: a b c d e f g
        0x6F  // 9: a b c d f g
    };

    if (chiffre < 0 || chiffre > 9) {
        return;
    }

    const unsigned char masque = masques[static_cast<std::size_t>(chiffre)];
    const int epaisseur = echelle;
    const int longueur = 4 * echelle;

    auto segment = [&](unsigned char bit, int rx, int ry, int rw, int rh) {
        if ((masque & bit) != 0U) {
            dessinerRectanglePlein(renderer, x + rx, y + ry, rw, rh, couleur);
        }
    };

    segment(0x01, epaisseur, 0, longueur, epaisseur);                                   // a
    segment(0x02, epaisseur + longueur, epaisseur, epaisseur, longueur);                // b
    segment(0x04, epaisseur + longueur, (2 * epaisseur) + longueur, epaisseur, longueur); // c
    segment(0x08, epaisseur, (2 * epaisseur) + (2 * longueur), longueur, epaisseur);    // d
    segment(0x10, 0, (2 * epaisseur) + longueur, epaisseur, longueur);                  // e
    segment(0x20, 0, epaisseur, epaisseur, longueur);                                    // f
    segment(0x40, epaisseur, epaisseur + longueur, longueur, epaisseur);                // g
}

void dessinerNombre(SDL_Renderer* renderer, int valeur, int x, int y, int echelle, SDL_Color couleur) {
    const std::string texte = std::to_string(std::max(0, valeur));
    const int largeurChiffre = (2 * echelle) + (4 * echelle);
    const int espace = 2 * echelle;

    int curseurX = x;
    for (char caractere : texte) {
        const int chiffre = caractere - '0';
        dessinerChiffre7Segments(renderer, chiffre, curseurX, y, echelle, couleur);
        curseurX += largeurChiffre + espace;
    }
}

void dessinerDeuxPoints7Segments(SDL_Renderer* renderer, int x, int y, int echelle, SDL_Color couleur) {
    const int taillePoint = std::max(1, echelle);
    const int offsetX = (3 * echelle) - (taillePoint / 2);
    dessinerRectanglePlein(renderer, x + offsetX, y + (3 * echelle), taillePoint, taillePoint, couleur);
    dessinerRectanglePlein(renderer, x + offsetX, y + (7 * echelle), taillePoint, taillePoint, couleur);
}

void dessinerTimerMMSS(SDL_Renderer* renderer, float secondesRestantes, int x, int y, int echelle, SDL_Color couleur) {
    const int totalSecondes = std::max(0, static_cast<int>(std::ceil(secondesRestantes)));
    const int minutes = (totalSecondes / 60) % 100;
    const int secondes = totalSecondes % 60;

    const int minuteDizaine = minutes / 10;
    const int minuteUnite = minutes % 10;
    const int secondeDizaine = secondes / 10;
    const int secondeUnite = secondes % 10;

    const int largeurChiffre = 6 * echelle;
    const int espace = 2 * echelle;
    const int largeurDeuxPoints = 2 * echelle;

    int curseurX = x;
    dessinerChiffre7Segments(renderer, minuteDizaine, curseurX, y, echelle, couleur);
    curseurX += largeurChiffre + espace;

    dessinerChiffre7Segments(renderer, minuteUnite, curseurX, y, echelle, couleur);
    curseurX += largeurChiffre + espace;

    dessinerDeuxPoints7Segments(renderer, curseurX, y, echelle, couleur);
    curseurX += largeurDeuxPoints + espace;

    dessinerChiffre7Segments(renderer, secondeDizaine, curseurX, y, echelle, couleur);
    curseurX += largeurChiffre + espace;

    dessinerChiffre7Segments(renderer, secondeUnite, curseurX, y, echelle, couleur);
}

int largeurNombre7Segments(int valeur, int echelle) {
    const int nbChiffres = static_cast<int>(std::to_string(std::max(0, valeur)).size());
    const int largeurChiffre = 6 * echelle;
    const int espace = 2 * echelle;
    return (nbChiffres * largeurChiffre) + ((nbChiffres - 1) * espace);
}

void dessinerSlash7Segments(SDL_Renderer* renderer, int x, int y, int echelle, SDL_Color couleur) {
    SDL_SetRenderDrawColor(renderer, couleur.r, couleur.g, couleur.b, couleur.a);
    const int largeur = 4 * echelle;
    const int hauteur = 10 * echelle;

    for (int epaisseur = 0; epaisseur < std::max(1, echelle); ++epaisseur) {
        SDL_RenderDrawLine(renderer, x + epaisseur, y + hauteur, x + largeur + epaisseur, y);
    }
}

int largeurCompteurKillsPixel(int kills, int objectif, int echelle) {
    const int espace = 2 * echelle;
    const int largeurLabel = largeurTextePixel("KILLS", echelle);
    const int largeurDeuxPoints = 2 * echelle;
    const int largeurSlash = 4 * echelle;
    const int largeurKills = largeurNombre7Segments(kills, echelle);
    const int largeurObjectif = largeurNombre7Segments(objectif, echelle);

    return largeurLabel
           + espace
           + largeurDeuxPoints
           + espace
           + largeurKills
           + espace
           + largeurSlash
           + espace
           + largeurObjectif;
}

void dessinerCompteurKills(SDL_Renderer* renderer, int kills, int objectif, int x, int y, int echelle) {
    const SDL_Color couleurLabel{220, 228, 245, 255};
    const SDL_Color couleurValeur = (kills >= objectif) ? SDL_Color{85, 235, 130, 255} : SDL_Color{245, 245, 245, 255};
    const SDL_Color couleurObjectif{180, 190, 208, 255};
    const int espace = 2 * echelle;
    const int largeurDeuxPoints = 2 * echelle;
    const int largeurSlash = 4 * echelle;

    int curseurX = x;
    constexpr const char* LABEL_KILLS = "KILLS";
    dessinerTextePixel(renderer, LABEL_KILLS, curseurX, y, echelle, couleurLabel);
    curseurX += largeurTextePixel(LABEL_KILLS, echelle) + espace;

    dessinerDeuxPoints7Segments(renderer, curseurX, y, echelle, couleurLabel);
    curseurX += largeurDeuxPoints + espace;

    dessinerNombre(renderer, kills, curseurX, y, echelle, couleurValeur);
    curseurX += largeurNombre7Segments(kills, echelle) + espace;

    dessinerSlash7Segments(renderer, curseurX, y, echelle, couleurLabel);
    curseurX += largeurSlash + espace;

    dessinerNombre(renderer, objectif, curseurX, y, echelle, couleurObjectif);
}

const std::array<const char*, 7>& motifLettre(char caractere) {
    static constexpr std::array<const char*, 7> motifVide{
        "00000", "00000", "00000", "00000", "00000", "00000", "00000"};
    static constexpr std::array<const char*, 7> motifG{
        "01110", "10001", "10000", "10111", "10001", "10001", "01110"};
    static constexpr std::array<const char*, 7> motifA{
        "01110", "10001", "10001", "11111", "10001", "10001", "10001"};
    static constexpr std::array<const char*, 7> motifB{
        "11110", "10001", "10001", "11110", "10001", "10001", "11110"};
    static constexpr std::array<const char*, 7> motifF{
        "11111", "10000", "10000", "11110", "10000", "10000", "10000"};
    static constexpr std::array<const char*, 7> motifN{
        "10001", "11001", "10101", "10011", "10001", "10001", "10001"};
    static constexpr std::array<const char*, 7> motifS{
        "01111", "10000", "10000", "01110", "00001", "00001", "11110"};
    static constexpr std::array<const char*, 7> motifZ{
        "11111", "00001", "00010", "00100", "01000", "10000", "11111"};
    static constexpr std::array<const char*, 7> motifH{
        "10001", "10001", "10001", "11111", "10001", "10001", "10001"};
    static constexpr std::array<const char*, 7> motifM{
        "10001", "11011", "10101", "10101", "10001", "10001", "10001"};
    static constexpr std::array<const char*, 7> motifE{
        "11111", "10000", "10000", "11110", "10000", "10000", "11111"};
    static constexpr std::array<const char*, 7> motifO{
        "01110", "10001", "10001", "10001", "10001", "10001", "01110"};
    static constexpr std::array<const char*, 7> motifP{
        "11110", "10001", "10001", "11110", "10000", "10000", "10000"};
    static constexpr std::array<const char*, 7> motifV{
        "10001", "10001", "10001", "10001", "01010", "01010", "00100"};
    static constexpr std::array<const char*, 7> motifR{
        "11110", "10001", "10001", "11110", "10100", "10010", "10001"};
    static constexpr std::array<const char*, 7> motifC{
        "01110", "10001", "10000", "10000", "10000", "10001", "01110"};
    static constexpr std::array<const char*, 7> motifU{
        "10001", "10001", "10001", "10001", "10001", "10001", "01110"};
    static constexpr std::array<const char*, 7> motifK{
        "10001", "10010", "10100", "11000", "10100", "10010", "10001"};
    static constexpr std::array<const char*, 7> motifI{
        "11111", "00100", "00100", "00100", "00100", "00100", "11111"};
    static constexpr std::array<const char*, 7> motifL{
        "10000", "10000", "10000", "10000", "10000", "10000", "11111"};
    static constexpr std::array<const char*, 7> motifD{
        "11110", "10001", "10001", "10001", "10001", "10001", "11110"};
    static constexpr std::array<const char*, 7> motifT{
        "11111", "00100", "00100", "00100", "00100", "00100", "00100"};
    static constexpr std::array<const char*, 7> motifEspace{
        "00000", "00000", "00000", "00000", "00000", "00000", "00000"};

    switch (std::toupper(static_cast<unsigned char>(caractere))) {
        case 'G':
            return motifG;
        case 'A':
            return motifA;
        case 'B':
            return motifB;
        case 'F':
            return motifF;
        case 'N':
            return motifN;
        case 'S':
            return motifS;
        case 'Z':
            return motifZ;
        case 'H':
            return motifH;
        case 'M':
            return motifM;
        case 'E':
            return motifE;
        case 'O':
            return motifO;
        case 'P':
            return motifP;
        case 'V':
            return motifV;
        case 'R':
            return motifR;
        case 'C':
            return motifC;
        case 'U':
            return motifU;
        case 'K':
            return motifK;
        case 'I':
            return motifI;
        case 'L':
            return motifL;
        case 'D':
            return motifD;
        case 'T':
            return motifT;
        case ' ':
            return motifEspace;
        default:
            return motifVide;
    }
}

int largeurTextePixel(const std::string& texte, int echelle) {
    int largeur = 0;
    for (char caractere : texte) {
        largeur += (caractere == ' ' ? 4 : 6) * echelle;
    }
    return largeur > 0 ? (largeur - echelle) : 0;
}

void dessinerTextePixel(SDL_Renderer* renderer, const std::string& texte, int x, int y, int echelle, SDL_Color couleur) {
    int curseurX = x;
    for (char caractere : texte) {
        const auto& motif = motifLettre(caractere);
        for (int ligne = 0; ligne < static_cast<int>(motif.size()); ++ligne) {
            const char* ligneMotif = motif[static_cast<std::size_t>(ligne)];
            for (int colonne = 0; ligneMotif[colonne] != '\0'; ++colonne) {
                if (ligneMotif[colonne] == '1') {
                    dessinerRectanglePlein(
                        renderer,
                        curseurX + (colonne * echelle),
                        y + (ligne * echelle),
                        echelle,
                        echelle,
                        couleur);
                }
            }
        }

        curseurX += (caractere == ' ' ? 4 : 6) * echelle;
    }
}

} // namespace

bool Game::initialize(const std::string& title, int width, int height) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << '\n';
        return false;
    }

    window_.reset(SDL_CreateWindow(
        title.c_str(),
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width,
        height,
        SDL_WINDOW_SHOWN));

    if (!window_) {
        std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << '\n';
        SDL_Quit();
        return false;
    }

    renderer_.reset(SDL_CreateRenderer(
        window_.get(),
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC));

    if (!renderer_) {
        std::cerr << "SDL_CreateRenderer failed: " << SDL_GetError() << '\n';
        window_.reset();
        SDL_Quit();
        return false;
    }

    SDL_SetRenderDrawBlendMode(renderer_.get(), SDL_BLENDMODE_BLEND);

    currentLevel_ = 1;
    loadLevel(currentLevel_);
    if (cheminEnnemis_.empty()) {
        std::cerr << "Echec de chargement du niveau initial.\n";
        renderer_.reset();
        window_.reset();
        SDL_Quit();
        return false;
    }

    initialized_ = true;
    return true;
}

void Game::run() {
    if (!initialized_) {
        return;
    }

    std::uint64_t tempsPrecedent = SDL_GetTicks64();
    bool running = true;

    while (running) {
        running = processEvents();
        if (!running) {
            break;
        }

        const std::uint64_t tempsActuel = SDL_GetTicks64();
        float deltaTime = static_cast<float>(tempsActuel - tempsPrecedent) / 1000.0f;
        tempsPrecedent = tempsActuel;
        deltaTime = std::min(deltaTime, 0.05f);

        update(deltaTime);
        render();
    }

    renderer_.reset();
    window_.reset();
    SDL_Quit();
    initialized_ = false;
}

bool Game::processEvents() {
    SDL_Event event{};
    while (SDL_PollEvent(&event) != 0) {
        if (event.type == SDL_QUIT) {
            return false;
        }
        //j'ai rajouté ca pr bloquer les commande pdt que le jeu est en pause prcq on pourvait tjrs jouer enft mdr
        if (modePause_) {
            if (event.type == SDL_KEYDOWN && event.key.keysym.scancode == SDL_SCANCODE_ESCAPE) {
                return false;
            }

            if (event.type == SDL_KEYDOWN && event.key.keysym.scancode == SDL_SCANCODE_SPACE) {
                modePause_ = false;
            }

            continue;
        }

        //switch pour les commandes claviers 
        if (event.type == SDL_KEYDOWN) {
            switch (event.key.keysym.scancode) { // selec des tours
                case SDL_SCANCODE_1:
                    towerTypeSelectionnee_ = TowerType::Basic;
                    modePlacementTour_ = true;
                    selectedTowerIndex_ = -1;
                    break;

                case SDL_SCANCODE_2:
                    towerTypeSelectionnee_ = TowerType::Sniper;
                    modePlacementTour_ = true;
                    selectedTowerIndex_ = -1;
                    break;

                case SDL_SCANCODE_3:
                    towerTypeSelectionnee_ = TowerType::Cannon;
                    modePlacementTour_ = true;
                    selectedTowerIndex_ = -1;
                    break;

                case SDL_SCANCODE_4:
                    towerTypeSelectionnee_ = TowerType::Freezing;
                    modePlacementTour_ = true;
                    selectedTowerIndex_ = -1;
                    break;

                case SDL_SCANCODE_5:
                    towerTypeSelectionnee_ = TowerType::Antiair;
                    modePlacementTour_ = true;
                    selectedTowerIndex_ = -1;
                    break;

                default:
                    break;
            }
            switch (event.key.keysym.scancode) { //selec des cases ou placer la tour
                case SDL_SCANCODE_LEFT:
                    ColonnecarteSelec_ = std::max(0, ColonnecarteSelec_ - 1);
                    break;

                case SDL_SCANCODE_RIGHT:
                    ColonnecarteSelec_ = std::min(static_cast<int>(map_.getLargeur()) - 1, ColonnecarteSelec_ + 1);
                    break;

                case SDL_SCANCODE_UP:
                    LignecarteSelec_ = std::max(0, LignecarteSelec_ - 1);
                    break;

                case SDL_SCANCODE_DOWN:
                    LignecarteSelec_ = std::min(static_cast<int>(map_.getHauteur()) - 1, LignecarteSelec_ + 1);
                    break;

                default:
                    break;
            }
        }

        if (event.type == SDL_KEYDOWN && event.key.keysym.scancode == SDL_SCANCODE_P) {
            PlacementTrouClavier();
        }


        if (event.type == SDL_KEYDOWN && event.key.keysym.scancode == SDL_SCANCODE_ESCAPE) {
            return false;
        }

        if (event.type == SDL_KEYDOWN && event.key.keysym.scancode == SDL_SCANCODE_RETURN) {
            if (gameState_ == GameState::Playing && !waveEnCours_ && !modePause_) {
                lancerVagueSuivante();
            }
        }

        if (event.type == SDL_KEYDOWN && event.key.keysym.scancode == SDL_SCANCODE_SPACE) {
            if (gameState_ == GameState::Playing) {
                modePause_ = !modePause_;
            }
        }

        if (event.type == SDL_KEYDOWN && event.key.keysym.scancode == SDL_SCANCODE_B) {
            if (gameState_ == GameState::Playing) {
                //B pour entrer ou sortir ddu shop
                const TowerShopEntry* configTourSelectionnee = trouverConfigTour(towerTypeSelectionnee_);
                if (modePlacementTour_) {
                    modePlacementTour_ = false;
                } else if (configTourSelectionnee != nullptr && money_ >= configTourSelectionnee->cost) {
                    selectedTowerIndex_ = -1;
                    modePlacementTour_ = true;
                }
            }
        }

        if (event.type == SDL_MOUSEMOTION) {
            sourisConnue_ = true;
            sourisX_ = event.motion.x;
            sourisY_ = event.motion.y;
        }

        if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
            sourisConnue_ = true;
            sourisX_ = event.button.x;
            sourisY_ = event.button.y;

            if (gameState_ != GameState::Playing) {
                continue;
            }

            if (modePlacementTour_) {
                //si mode placement clic tente de poser la tour sur la grille.
                PlacementTrouSouris(event.button.x, event.button.y);
                continue;
            }

            //sinon clic sur une entree du shop.
            const auto& toursShop = catalogueTours();
            const auto casesAchat = calculerCasesAchatTours();
            bool clicShop = false;
            for (std::size_t i = 0; i < toursShop.size() && i < casesAchat.size(); ++i) {
                if (!pointDansRectangle(event.button.x, event.button.y, casesAchat[i])) {
                    continue;
                }

                clicShop = true;
                towerTypeSelectionnee_ = toursShop[i].type;
                selectedTowerIndex_ = -1;
                if (money_ >= toursShop[i].cost) {
                    modePlacementTour_ = true;
                }
                break;
            }
            if (clicShop) {
                continue;
            }

            //clic bouton upgrade
            if (selectedTowerIndex_ >= 0 && selectedTowerIndex_ < static_cast<int>(towers_.size())) {
                const SDL_Rect boutonUpgrade = calculerBoutonUpgrade();
                if (pointDansRectangle(event.button.x, event.button.y, boutonUpgrade)) {
                    const std::size_t indexSelectionne = static_cast<std::size_t>(selectedTowerIndex_);
                    if (indexSelectionne < towers_.size() && towers_[indexSelectionne] && money_ >= COUT_UPGRADE_TOUR) {
                        towers_[indexSelectionne]->upgrade();
                        money_ -= COUT_UPGRADE_TOUR;
                    }
                    continue;
                }
            }

            //clic sur tour deja placer affiche niveau et prix pour nouvelle upgrade 
            const int indexTourCliquee = indexTourDepuisPointEcran(event.button.x, event.button.y);
            if (indexTourCliquee >= 0) {
                selectedTowerIndex_ = indexTourCliquee;
                continue;
            }

            selectedTowerIndex_ = -1;
        }
    }

    return true;
}

void Game::loadLevel(int level) {
    if (level < 1 || level > NOMBRE_MAX_NIVEAUX) {
        std::cerr << "Niveau invalide: " << level << '\n';
        return;
    }

    const LevelConfig config = construireConfigurationNiveau(level);
    if (config.mapFile.empty()) {
        std::cerr << "la config du niveau est vide" << level << ".\n";
        return;
    }

    currentLevel_ = level;
    gameState_ = GameState::Playing;
    levelTimerSeconds_ = config.timerSeconds;
    enemiesKilled_ = 0;
    enemiesToKillObjective_ = config.targetKills;
    ennemisParVagueBase_ = config.ennemisParVagueBase;
    ennemisParVagueIncrement_ = config.ennemisParVagueIncrement;
    spawnIntervalSeconds_ = std::max(0.10f, config.spawnIntervalSeconds);
    levelHpMultiplier_ = config.hpMultiplier;
    levelSpeedMultiplier_ = config.speedMultiplier;
    money_ = 0;
    baseHealth_ = BASE_HEALTH_PAR_NIVEAU;
    currentWave_ = 0;
    enemiesToSpawn_ = 0;
    spawnTimer_ = 0.0f;
    enemiesSpawnedInWave_ = 0;
    waveEnCours_ = false;
    waveCompleteAffichee_ = false;
    modePlacementTour_ = false;
    towerTypeSelectionnee_ = TowerType::Basic;
    selectedTowerIndex_ = -1;
    sourisConnue_ = false;
    sourisX_ = 0;
    sourisY_ = 0;
    enemies_.clear();
    projectiles_.clear();
    towers_.clear();

    map_ = Map{};
    if (!map_.chargerTxt(config.mapFile)) {
        std::cerr << " chargement de la carte ne fonctione pas : " << config.mapFile << "\n";
        return;
    }

    cheminEnnemis_ = map_.extraireChemin();
    if (cheminEnnemis_.empty()) {
        std::cerr << "Attention: aucun chemin Start -> End n'a ete trouve pour le niveau " << currentLevel_ << ".\n";
        return;
    }

    const auto& buildableTiles = map_.getBuildablePositions();
    if (!buildableTiles.empty()) {
        ColonnecarteSelec_ = buildableTiles.front().first;
        LignecarteSelec_ = buildableTiles.front().second;
    } else {
        ColonnecarteSelec_ = 0;
        LignecarteSelec_ = 0;
    }

    std::pair<int, int> tourInitiale = config.tourInitialeCase;
    const bool caseInitialeDansBornes = tourInitiale.first >= 0
                                        && tourInitiale.second >= 0
                                        && map_.estDansLesBornes(
                                            static_cast<std::size_t>(tourInitiale.first),
                                            static_cast<std::size_t>(tourInitiale.second));
    const bool caseInitialeBuildable = caseInitialeDansBornes
                                       && map_.at(static_cast<std::size_t>(tourInitiale.first), static_cast<std::size_t>(tourInitiale.second)).getType() == TileType::Buildable;
    if (!caseInitialeBuildable && !buildableTiles.empty()) {
        tourInitiale = buildableTiles.front();
    }

    if (caseBuildableLibre(tourInitiale.first, tourInitiale.second)) {
        const float tourX = (static_cast<float>(tourInitiale.first) + 0.5f) * static_cast<float>(TAILLE_CASE);
        const float tourY = (static_cast<float>(tourInitiale.second) + 0.5f) * static_cast<float>(TAILLE_CASE);
        towers_.push_back(std::make_unique<BasicTower>(tourX, tourY, STATS_TOUR_BASE, SDL_Color{52, 122, 235, 255}));
    }

    if (currentLevel_ >= 2 && buildableTiles.size() >= 2U) {
        const auto [sniperXCase, sniperYCase] = buildableTiles[1];
        if (caseBuildableLibre(sniperXCase, sniperYCase)) {
            const float sniperX = (static_cast<float>(sniperXCase) + 0.5f) * static_cast<float>(TAILLE_CASE);
            const float sniperY = (static_cast<float>(sniperYCase) + 0.5f) * static_cast<float>(TAILLE_CASE);
            towers_.push_back(std::make_unique<SniperTower>(sniperX, sniperY, STATS_TOUR_SNIPER, SDL_Color{80, 190, 100, 255}));
        }
    }

    lancerVagueSuivante();
    std::cout << "Niveau " << currentLevel_
              << " charge (" << enemiesToKillObjective_
              << " kills en " << static_cast<int>(levelTimerSeconds_)
              << " secondes).\n";
}

void Game::update(float deltaTime) {
    if (gameState_ != GameState::Playing) {
        return;
    }

    if (modePause_) {
        return;
    }

    if (deltaTime > 0.0f) {
        levelTimerSeconds_ = std::max(0.0f, levelTimerSeconds_ - deltaTime);
    }

    if (waveEnCours_ && enemiesToSpawn_ > 0) {
        // Timer de spawn progressif base sur deltaTime.
        spawnTimer_ += deltaTime;
        essayerSpawnEnnemi();
    }

    for (const auto& enemy : enemies_) {
        if (enemy) {
            enemy->update(deltaTime);
        }
    }

    //si ennemy arrive a end -1 pv
    for (const auto& enemy : enemies_) {
        if (!enemy) {
            continue;
        }

        if (enemy->getState() == EnemyState::Alive && enemy->estArrive()) {
            baseHealth_ = std::max(0, baseHealth_ - 1);
            enemy->marquerCommeMort();
        }
    }

    for (const auto& tower : towers_) {
        if (tower) {
            tower->update(deltaTime, enemies_, projectiles_);
        }
    }

    for (const auto& projectile : projectiles_) {
        if (projectile) {
            projectile->update(deltaTime);
        }
    }

    //on fait le menage des projectile plus actifs
    projectiles_.erase(
        std::remove_if(
            projectiles_.begin(),
            projectiles_.end(),
            [](const std::unique_ptr<Projectile>& projectile) {
                return !projectile || !projectile->estActif();
            }),
        projectiles_.end());

    //on suppr tt les ennemis qui sont mort x-(
    enemies_.erase(
        std::remove_if(
            enemies_.begin(),
            enemies_.end(),
            [this](const std::unique_ptr<Enemy>& enemy) {
                if (!enemy) {
                    return true;
                }

                if (enemy->getState() != EnemyState::Dead) {
                    return false;
                }

                //si ennemmi mort avant end alors on gagne money et score augmente
                if (!enemy->estArrive() && !enemy->estRecompenseDonnee()) {
                    money_ += enemy->getReward();
                    ++enemiesKilled_;
                    enemy->marquerRecompenseDonnee();
                }

                return true;
            }),
        enemies_.end());

    if (enemiesKilled_ >= enemiesToKillObjective_) {
        if (currentLevel_ < NOMBRE_MAX_NIVEAUX) {
            const int prochainNiveau = currentLevel_ + 1;
            std::cout << "SUCCESS - passage au niveau " << prochainNiveau << ".\n";
            loadLevel(prochainNiveau);
        } else {
            terminerPartie(GameState::Completed);
            std::cout << "GAME COMPLETED\n";
        }
        return;
    }

    if (baseHealth_ <= 0) {
        terminerPartie(GameState::Failed);
        std::cout << "GAME OVER\n";
        return;
    }

    if (levelTimerSeconds_ <= 0.0f && enemiesKilled_ < enemiesToKillObjective_) {
        terminerPartie(GameState::Failed);
        std::cout << "GAME OVER\n";
        return;
    }

    if (waveEnCours_ && enemiesToSpawn_ == 0 && enemies_.empty()) {
        waveEnCours_ = false;
        if (!waveCompleteAffichee_) {
            waveCompleteAffichee_ = true;
            std::cout << "Wave Complete - appuie sur SPACE pour lancer la vague " << (currentWave_ + 1) << ".\n";
        }
    }
}

void Game::terminerPartie(GameState nouvelEtat) {
    if (nouvelEtat == GameState::Playing) {
        return;
    }

    gameState_ = nouvelEtat;
    waveEnCours_ = false;
    enemiesToSpawn_ = 0;
    spawnTimer_ = 0.0f;
    modePlacementTour_ = false;
}

void Game::lancerVagueSuivante() {
    if (gameState_ != GameState::Playing || cheminEnnemis_.empty() || waveEnCours_) {
        return;
    }

    ++currentWave_;
    enemiesToSpawn_ = ennemisParVagueBase_ + ((currentWave_ - 1) * ennemisParVagueIncrement_);
    spawnTimer_ = 0.0f;
    enemiesSpawnedInWave_ = 0;
    waveEnCours_ = true;
    waveCompleteAffichee_ = false;

    std::cout << "Niveau " << currentLevel_ << " - Wave " << currentWave_ << " lancee (" << enemiesToSpawn_ << " ennemis).\n";
}

void Game::essayerSpawnEnnemi() {
    if (gameState_ != GameState::Playing || !waveEnCours_ || enemiesToSpawn_ <= 0) {
        return;
    }

    if (spawnTimer_ < spawnIntervalSeconds_) {
        return;
    }

    //remise du timer a 0 sinon plus de 1 spawn par frame
    spawnTimer_ = 0.0f;

    const EnemyProfile& profile = profilEnnemiPourSpawn(currentLevel_, currentWave_, enemiesSpawnedInWave_);
    const float multiplicateurVagueHp = 1.0f + (static_cast<float>(std::max(0, currentWave_ - 1)) * MULTIPLICATEUR_HP_PAR_VAGUE);
    const float multiplicateurVagueVitesse = 1.0f + (static_cast<float>(std::max(0, currentWave_ - 1)) * MULTIPLICATEUR_VITESSE_PAR_VAGUE);
    std::uniform_real_distribution<float> variationHpDistribution(0.95f, 1.10f);
    std::uniform_real_distribution<float> variationVitesseDistribution(0.97f, 1.08f);

    const float hpAjuste = static_cast<float>(profile.baseHp)
                           * levelHpMultiplier_
                           * multiplicateurVagueHp
                           * variationHpDistribution(randomGenerator_);
    const int pointsDeVie = std::max(1, static_cast<int>(std::round(hpAjuste)));

    const float vitesseEnnemi = profile.baseSpeed
                                * levelSpeedMultiplier_
                                * multiplicateurVagueVitesse
                                * variationVitesseDistribution(randomGenerator_);

    std::unique_ptr<Enemy> enemy = profile.factory(vitesseEnnemi, pointsDeVie, profile.reward);
    enemy->setChemin(cheminEnnemis_, TAILLE_CASE);
    enemies_.push_back(std::move(enemy));
    ++enemiesSpawnedInWave_;
    --enemiesToSpawn_;
}

SDL_Rect Game::calculerZoneShop() const {
    if (!renderer_) {
        return SDL_Rect{0, 0, 0, 0};
    }

    int largeurFenetre = 0;
    int hauteurFenetre = 0;
    SDL_GetRendererOutputSize(renderer_.get(), &largeurFenetre, &hauteurFenetre);
    (void)hauteurFenetre;

    const int shopX = std::max(8, largeurFenetre - SHOP_LARGEUR - SHOP_MARGE);
    return SDL_Rect{shopX, SHOP_MARGE, SHOP_LARGEUR, SHOP_HAUTEUR};
}

std::array<SDL_Rect, NOMBRE_TOURS_SHOP> Game::calculerCasesAchatTours() const {
    const SDL_Rect zoneShop = calculerZoneShop();
    std::array<SDL_Rect, NOMBRE_TOURS_SHOP> cases{};

    for (std::size_t i = 0; i < cases.size(); ++i) {
        const int y = zoneShop.y + SHOP_CASE_OFFSET_Y + static_cast<int>(i) * (SHOP_CASE_HAUTEUR + SHOP_CASE_ESPACEMENT_Y);
        cases[i] = SDL_Rect{
            zoneShop.x + SHOP_CASE_OFFSET_X,
            y,
            SHOP_CASE_LARGEUR,
            SHOP_CASE_HAUTEUR};
    }

    return cases;
}

SDL_Rect Game::calculerBoutonUpgrade() const {
    const SDL_Rect zoneShop = calculerZoneShop();
    return SDL_Rect{
        zoneShop.x + SHOP_CASE_OFFSET_X,
        zoneShop.y + SHOP_BOUTON_UPGRADE_OFFSET_Y,
        SHOP_CASE_LARGEUR,
        SHOP_BOUTON_UPGRADE_HAUTEUR};
}

bool Game::pointDansRectangle(int x, int y, const SDL_Rect& rectangle) const {
    return x >= rectangle.x && x < (rectangle.x + rectangle.w) && y >= rectangle.y && y < (rectangle.y + rectangle.h);
}

bool Game::convertirSourisEnCase(int sourisX, int sourisY, int& colonne, int& ligne) const {
    int largeurFenetre = 0;
    int hauteurFenetre = 0;
    SDL_GetRendererOutputSize(renderer_.get(), &largeurFenetre, &hauteurFenetre);

    const int nbColonnes = static_cast<int>(map_.getLargeur());
    const int nbLignes = static_cast<int>(map_.getHauteur());
    const int largeurGrille = nbColonnes * TAILLE_CASE;
    const int hauteurGrille = nbLignes * TAILLE_CASE;
    const int origineX = (largeurFenetre - largeurGrille) / 2;
    const int origineY = (hauteurFenetre - hauteurGrille) / 2;

    const int localX = sourisX - origineX;
    const int localY = sourisY - origineY;
    if (localX < 0 || localY < 0) {
        return false;
    }

    colonne = localX / TAILLE_CASE;
    ligne = localY / TAILLE_CASE;
    if (colonne < 0 || ligne < 0 || colonne >= nbColonnes || ligne >= nbLignes) {
        return false;
    }

    return true;
}

bool Game::caseBuildableLibre(int colonne, int ligne) const {
    if (colonne < 0 || ligne < 0) {
        return false;
    }

    const std::size_t x = static_cast<std::size_t>(colonne);
    const std::size_t y = static_cast<std::size_t>(ligne);
    if (!map_.estDansLesBornes(x, y)) {
        return false;
    }

    if (map_.at(x, y).getType() != TileType::Buildable) {
        return false;
    }

    const float centreX = (static_cast<float>(colonne) + 0.5f) * static_cast<float>(TAILLE_CASE);
    const float centreY = (static_cast<float>(ligne) + 0.5f) * static_cast<float>(TAILLE_CASE);

    const bool dejaOccupe = std::any_of(
        towers_.begin(),
        towers_.end(),
        [centreX, centreY](const std::unique_ptr<Tower>& tower) {
            if (!tower) {
                return false;
            }

            return std::abs(tower->getX() - centreX) < 0.01f && std::abs(tower->getY() - centreY) < 0.01f;
        });

    if (dejaOccupe) {
        return false;
    }

    return true;
}

int Game::indexTourDepuisPointEcran(int sourisX, int sourisY) const {
    int largeurFenetre = 0;
    int hauteurFenetre = 0;
    SDL_GetRendererOutputSize(renderer_.get(), &largeurFenetre, &hauteurFenetre);

    const int largeurGrille = static_cast<int>(map_.getLargeur()) * TAILLE_CASE;
    const int hauteurGrille = static_cast<int>(map_.getHauteur()) * TAILLE_CASE;
    const int origineX = (largeurFenetre - largeurGrille) / 2;
    const int origineY = (hauteurFenetre - hauteurGrille) / 2;

    for (std::size_t i = 0; i < towers_.size(); ++i) {
        const std::unique_ptr<Tower>& tower = towers_[i];
        if (!tower) {
            continue;
        }

        const SDL_Rect zoneTour{
            origineX + static_cast<int>(tower->getX()) - (TAILLE_TOUR / 2),
            origineY + static_cast<int>(tower->getY()) - (TAILLE_TOUR / 2),
            TAILLE_TOUR,
            TAILLE_TOUR};

        if (pointDansRectangle(sourisX, sourisY, zoneTour)) {
            return static_cast<int>(i);
        }
    }

    return -1;
}

void Game::PlacementTrouSouris(int sourisX, int sourisY) {
    const TowerShopEntry* configTour = trouverConfigTour(towerTypeSelectionnee_);
    if (!modePlacementTour_ || configTour == nullptr || money_ < configTour->cost) {
        return;
    }

    int colonne = 0;
    int ligne = 0;
    if (!convertirSourisEnCase(sourisX, sourisY, colonne, ligne)) {
        return;
    }

    if (!caseBuildableLibre(colonne, ligne)) {
        return;
    }

    const float centreX = (static_cast<float>(colonne) + 0.5f) * static_cast<float>(TAILLE_CASE);
    const float centreY = (static_cast<float>(ligne) + 0.5f) * static_cast<float>(TAILLE_CASE);

    towers_.push_back(configTour->factory(centreX, centreY, configTour->stats, configTour->iconColor));
    selectedTowerIndex_ = static_cast<int>(towers_.size()) - 1;
    money_ -= configTour->cost;
    modePlacementTour_ = false;
}

//fct pr gerer achat d'upgrade avk le clavier
int Game::caseContientTour(int colonne, int ligne) const {
    if (colonne < 0 || ligne < 0) {return -1;}

    const float centreX = (static_cast<float>(colonne) + 0.5f) * static_cast<float>(TAILLE_CASE);
    const float centreY = (static_cast<float>(ligne) + 0.5f) * static_cast<float>(TAILLE_CASE);

    for (std::size_t i = 0; i < towers_.size(); ++i) {
        const auto& tower = towers_[i];
        if (!tower) {continue;}

        if (std::abs(tower->getX() - centreX) < 0.01f &&std::abs(tower->getY() - centreY) < 0.01f) {
            return static_cast<int>(i);}
    }
    return -1;
}

void Game::PlacementTrouClavier() {
    const int indexTour = caseContientTour(ColonnecarteSelec_, LignecarteSelec_);

    //si ya une tour on upgrade avk P dcp
    if (indexTour >= 0) {
        selectedTowerIndex_ = indexTour;
        if (money_ >= COUT_UPGRADE_TOUR) {
            const std::size_t indexSelectionne = static_cast<std::size_t>(selectedTowerIndex_);
            if (indexSelectionne < towers_.size() && towers_[indexSelectionne]) {
                towers_[indexSelectionne]->upgrade();
                money_ -= COUT_UPGRADE_TOUR;
            }
        }
        return;
    }

    // si ya pas de tour alors on place normal
    const TowerShopEntry* configTour = trouverConfigTour(towerTypeSelectionnee_);
    if (!modePlacementTour_ || configTour == nullptr || money_ < configTour->cost) {
        return;
    }

    if (!caseBuildableLibre(ColonnecarteSelec_, LignecarteSelec_)) {
        return;
    }

    const float centreX = (static_cast<float>(ColonnecarteSelec_) + 0.5f) * static_cast<float>(TAILLE_CASE);
    const float centreY = (static_cast<float>(LignecarteSelec_) + 0.5f) * static_cast<float>(TAILLE_CASE);

    towers_.push_back(configTour->factory(centreX, centreY, configTour->stats, configTour->iconColor));
    selectedTowerIndex_ = static_cast<int>(towers_.size()) - 1;
    money_ -= configTour->cost;
    modePlacementTour_ = false;
}



void Game::render() {
    SDL_SetRenderDrawColor(renderer_.get(), 10, 10, 16, 255);
    SDL_RenderClear(renderer_.get());

    int largeurFenetre = 0;
    int hauteurFenetre = 0;
    SDL_GetRendererOutputSize(renderer_.get(), &largeurFenetre, &hauteurFenetre);

    const int nbColonnes = static_cast<int>(map_.getLargeur());
    const int nbLignes = static_cast<int>(map_.getHauteur());

    const int largeurGrille = nbColonnes * TAILLE_CASE;
    const int hauteurGrille = nbLignes * TAILLE_CASE;

    const int origineX = (largeurFenetre - largeurGrille) / 2;
    const int origineY = (hauteurFenetre - hauteurGrille) / 2;
    const SDL_Rect zoneShop = calculerZoneShop();
    const auto& toursShop = catalogueTours();
    const auto casesAchatTours = calculerCasesAchatTours();
    const SDL_Rect boutonUpgrade = calculerBoutonUpgrade();
    const TowerShopEntry* configTourSelectionnee = trouverConfigTour(towerTypeSelectionnee_);
    const int coutTourSelectionnee = (configTourSelectionnee != nullptr) ? configTourSelectionnee->cost : std::numeric_limits<int>::max();

    if (selectedTowerIndex_ >= static_cast<int>(towers_.size())) {
        selectedTowerIndex_ = -1;
    }

    for (int ligne = 0; ligne < nbLignes; ++ligne) {
        for (int colonne = 0; colonne < nbColonnes; ++colonne) {
            const TileType type = map_.at(static_cast<std::size_t>(colonne), static_cast<std::size_t>(ligne)).getType();
            const SDL_Color couleur = couleurPourType(type);

            SDL_Rect caseGrille{
                origineX + (colonne * TAILLE_CASE),
                origineY + (ligne * TAILLE_CASE),
                TAILLE_CASE,
                TAILLE_CASE};

            SDL_SetRenderDrawColor(renderer_.get(), couleur.r, couleur.g, couleur.b, couleur.a);
            SDL_RenderFillRect(renderer_.get(), &caseGrille);

            SDL_SetRenderDrawColor(renderer_.get(), 85, 85, 110, 255);
            SDL_RenderDrawRect(renderer_.get(), &caseGrille);
        }
    }
    //affichage case slectionne
    SDL_Rect caseCurseur{
        origineX + (ColonnecarteSelec_ * TAILLE_CASE),
        origineY + (LignecarteSelec_ * TAILLE_CASE),
        TAILLE_CASE,
        TAILLE_CASE
    };
    SDL_SetRenderDrawColor(renderer_.get(), 255, 255, 255, 255);
    SDL_RenderDrawRect(renderer_.get(), &caseCurseur);

    if (modePlacementTour_ && sourisConnue_) {
        int colonneCible = 0;
        int ligneCible = 0;
        if (convertirSourisEnCase(sourisX_, sourisY_, colonneCible, ligneCible)) {
            const bool placementValide = (configTourSelectionnee != nullptr)
                                         && (money_ >= coutTourSelectionnee)
                                         && caseBuildableLibre(colonneCible, ligneCible);
            SDL_Rect zonePlacement{
                origineX + (colonneCible * TAILLE_CASE),
                origineY + (ligneCible * TAILLE_CASE),
                TAILLE_CASE,
                TAILLE_CASE};

            const SDL_Color couleurPreview = placementValide ? SDL_Color{52, 199, 89, 110} : SDL_Color{255, 69, 58, 120};
            const SDL_Color couleurContour = placementValide ? SDL_Color{210, 255, 223, 220} : SDL_Color{255, 210, 210, 220};

            SDL_SetRenderDrawColor(
                renderer_.get(),
                couleurPreview.r,
                couleurPreview.g,
                couleurPreview.b,
                couleurPreview.a);
            SDL_RenderFillRect(renderer_.get(), &zonePlacement);

            SDL_SetRenderDrawColor(
                renderer_.get(),
                couleurContour.r,
                couleurContour.g,
                couleurContour.b,
                couleurContour.a);
            SDL_RenderDrawRect(renderer_.get(), &zonePlacement);
        }
    }

    for (std::size_t i = 0; i < towers_.size(); ++i) {
        const auto& tower = towers_[i];
        if (!tower) {
            continue;
        }

        const int tourX = origineX + static_cast<int>(tower->getX()) - (TAILLE_TOUR / 2);
        const int tourY = origineY + static_cast<int>(tower->getY()) - (TAILLE_TOUR / 2);
        SDL_Rect rectangleTour{tourX, tourY, TAILLE_TOUR, TAILLE_TOUR};

        const SDL_Color c = tower->getColor();
        SDL_SetRenderDrawColor(renderer_.get(), c.r, c.g, c.b, c.a);
        SDL_RenderFillRect(renderer_.get(), &rectangleTour);

        SDL_SetRenderDrawColor(renderer_.get(), 209, 226, 255, 255);
        SDL_RenderDrawRect(renderer_.get(), &rectangleTour);

        if (static_cast<int>(i) == selectedTowerIndex_) {
            SDL_SetRenderDrawColor(renderer_.get(), 250, 232, 145, 255);
            SDL_Rect cadreSelection{
                rectangleTour.x - 2,
                rectangleTour.y - 2,
                rectangleTour.w + 4,
                rectangleTour.h + 4};
            SDL_RenderDrawRect(renderer_.get(), &cadreSelection);
        }
    }

    for (const auto& enemy : enemies_) {
        if (!enemy || !enemy->estActif()) {
            continue;
        }

        const int ennemiX = origineX + static_cast<int>(enemy->getX()) - (TAILLE_ENNEMI / 2);
        const int ennemiY = origineY + static_cast<int>(enemy->getY()) - (TAILLE_ENNEMI / 2);

        if (enemy->estVivant()) {
            enemy->renderAlive(renderer_.get(), ennemiX, ennemiY, TAILLE_ENNEMI);

            // barre de vie au-dessus de l'ennemi.
            const int barreX = ennemiX + ((TAILLE_ENNEMI - LARGEUR_BARRE_VIE) / 2);
            const int barreY = ennemiY - 9;
            const float ratioVie = std::clamp(enemy->getRatioVie(), 0.0f, 1.0f);
            const int largeurVie = static_cast<int>(ratioVie * static_cast<float>(LARGEUR_BARRE_VIE));

            dessinerRectanglePlein(renderer_.get(), barreX, barreY, LARGEUR_BARRE_VIE, HAUTEUR_BARRE_VIE, SDL_Color{45, 45, 55, 255});
            dessinerRectanglePlein(renderer_.get(), barreX, barreY, largeurVie, HAUTEUR_BARRE_VIE, couleurPourBarreDeVie(ratioVie));
        }

        if (enemy->estEnExplosion()) {
            const float progression = std::clamp(enemy->getExplosionTimer() / DUREE_EXPLOSION_SECONDES, 0.0f, 1.0f);
            const int tailleExplosion = TAILLE_ENNEMI + static_cast<int>(progression * 26.0f);
            const int alphaExplosion = static_cast<int>(220.0f * (1.0f - progression));
            const int explosionX = origineX + static_cast<int>(enemy->getX()) - (tailleExplosion / 2);
            const int explosionY = origineY + static_cast<int>(enemy->getY()) - (tailleExplosion / 2);

            dessinerRectanglePlein(
                renderer_.get(),
                explosionX,
                explosionY,
                tailleExplosion,
                tailleExplosion,
                SDL_Color{255, 220, 70, static_cast<Uint8>(std::max(0, alphaExplosion))});
        }
    }

    for (const auto& projectile : projectiles_) {
        if (!projectile || !projectile->estActif()) {
            continue;
        }

        const int projectileX = origineX + static_cast<int>(projectile->getX()) - (TAILLE_PROJECTILE / 2);
        const int projectileY = origineY + static_cast<int>(projectile->getY()) - (TAILLE_PROJECTILE / 2);
        SDL_Rect rectangleProjectile{projectileX, projectileY, TAILLE_PROJECTILE, TAILLE_PROJECTILE};

        SDL_SetRenderDrawColor(renderer_.get(), 247, 223, 95, 255);
        SDL_RenderFillRect(renderer_.get(), &rectangleProjectile);

        SDL_SetRenderDrawColor(renderer_.get(), 255, 248, 215, 255);
        SDL_RenderDrawRect(renderer_.get(), &rectangleProjectile);
    }

    // affichage de  la base
    dessinerCoeur(renderer_.get(), 16, 14, 3);
    dessinerNombre(renderer_.get(), baseHealth_, 46, 16, 2, SDL_Color{245, 245, 245, 255});

    // affichage de argent
    dessinerRectanglePlein(renderer_.get(), 124, 18, 14, 10, SDL_Color{247, 223, 95, 255});
    dessinerRectanglePlein(renderer_.get(), 126, 20, 10, 2, SDL_Color{255, 248, 215, 255});
    dessinerNombre(renderer_.get(), money_, 146, 16, 2, SDL_Color{247, 223, 95, 255});

    // affichage de timer objectif .
    constexpr int ECHELLE_TIMER = 2;
    constexpr int LARGEUR_CHIFFRE_TIMER = 6 * ECHELLE_TIMER;
    constexpr int ESPACE_TIMER = 2 * ECHELLE_TIMER;
    constexpr int LARGEUR_DEUX_POINTS_TIMER = 2 * ECHELLE_TIMER;
    const int largeurTimer = (4 * LARGEUR_CHIFFRE_TIMER) + (3 * ESPACE_TIMER) + LARGEUR_DEUX_POINTS_TIMER;
    const int timerX = (largeurFenetre - largeurTimer) / 2;
    const int timerY = 16;
    dessinerTimerMMSS(renderer_.get(), levelTimerSeconds_, timerX, timerY, ECHELLE_TIMER, SDL_Color{245, 245, 245, 255});

    // Objectif de niveau 
    const int largeurKills = largeurCompteurKillsPixel(enemiesKilled_, enemiesToKillObjective_, ECHELLE_TIMER);
    const int limiteDroiteKills = std::max(12, zoneShop.x - 12 - largeurKills);
    int killsX = timerX + largeurTimer + 16;
    killsX = std::clamp(killsX, 12, limiteDroiteKills);
    dessinerCompteurKills(renderer_.get(), enemiesKilled_, enemiesToKillObjective_, killsX, timerY, ECHELLE_TIMER);

    // Shop
    const SDL_Color couleurFondShop{25, 30, 42, 235};
    const SDL_Color couleurContourShop = modePlacementTour_ ? SDL_Color{120, 220, 255, 255} : SDL_Color{90, 110, 140, 255};
    dessinerRectanglePlein(renderer_.get(), zoneShop.x, zoneShop.y, zoneShop.w, zoneShop.h, couleurFondShop);
    SDL_SetRenderDrawColor(renderer_.get(), couleurContourShop.r, couleurContourShop.g, couleurContourShop.b, couleurContourShop.a);
    SDL_RenderDrawRect(renderer_.get(), &zoneShop);

    dessinerTextePixel(renderer_.get(), "SHOP", zoneShop.x + 10, zoneShop.y + 8, 2, SDL_Color{235, 235, 245, 255});

    for (std::size_t i = 0; i < toursShop.size() && i < casesAchatTours.size(); ++i) {
        const TowerShopEntry& tour = toursShop[i];
        const SDL_Rect& caseTour = casesAchatTours[i];
        const bool achatPossible = money_ >= tour.cost;
        const bool estTypeSelectionne = towerTypeSelectionnee_ == tour.type;
        const SDL_Color couleurCase = achatPossible ? SDL_Color{52, 122, 235, 235} : SDL_Color{82, 86, 102, 220};
        const SDL_Color couleurCaseContour = estTypeSelectionne
                                                 ? SDL_Color{208, 245, 255, 255}
                                                 : (achatPossible ? SDL_Color{180, 215, 250, 255} : SDL_Color{140, 140, 155, 255});
        const SDL_Color couleurTexte = achatPossible ? SDL_Color{235, 240, 250, 255} : SDL_Color{155, 160, 175, 255};
        const SDL_Color couleurPrix = achatPossible ? SDL_Color{247, 223, 95, 255} : SDL_Color{145, 145, 158, 255};

        dessinerRectanglePlein(renderer_.get(), caseTour.x, caseTour.y, caseTour.w, caseTour.h, couleurCase);
        SDL_SetRenderDrawColor(renderer_.get(), couleurCaseContour.r, couleurCaseContour.g, couleurCaseContour.b, couleurCaseContour.a);
        SDL_RenderDrawRect(renderer_.get(), &caseTour);

        const SDL_Rect icone{
            caseTour.x + 6,
            caseTour.y + ((caseTour.h - 18) / 2),
            18,
            18};
        dessinerRectanglePlein(renderer_.get(), icone.x, icone.y, icone.w, icone.h, tour.iconColor);
        SDL_SetRenderDrawColor(renderer_.get(), 218, 230, 245, 255);
        SDL_RenderDrawRect(renderer_.get(), &icone);

        dessinerTextePixel(renderer_.get(), tour.label, caseTour.x + 30, caseTour.y + 9, 1, couleurTexte);

        const int coinX = caseTour.x + caseTour.w - 52;
        dessinerRectanglePlein(renderer_.get(), coinX, caseTour.y + 11, 8, 5, SDL_Color{247, 223, 95, 255});
        dessinerRectanglePlein(renderer_.get(), coinX + 1, caseTour.y + 12, 6, 1, SDL_Color{255, 248, 215, 255});
        dessinerNombre(renderer_.get(), tour.cost, coinX + 11, caseTour.y + 8, 1, couleurPrix);
    }

    const bool selectionTourValide = selectedTowerIndex_ >= 0
                                     && selectedTowerIndex_ < static_cast<int>(towers_.size())
                                     && towers_[static_cast<std::size_t>(selectedTowerIndex_)] != nullptr;
    const int infoY = zoneShop.y + SHOP_INFO_OFFSET_Y;
    dessinerTextePixel(renderer_.get(), "LEVEL", zoneShop.x + SHOP_CASE_OFFSET_X, infoY, 1, SDL_Color{205, 214, 232, 255});

    if (selectionTourValide) {
        const std::size_t indexSelectionne = static_cast<std::size_t>(selectedTowerIndex_);
        const int levelTour = towers_[indexSelectionne]->getLevel();
        dessinerNombre(renderer_.get(), levelTour, zoneShop.x + SHOP_CASE_OFFSET_X + 42, infoY - 1, 1, SDL_Color{240, 244, 252, 255});
    } else {
        dessinerTextePixel(renderer_.get(), "SELECT", zoneShop.x + SHOP_CASE_OFFSET_X + 42, infoY, 1, SDL_Color{145, 150, 166, 255});
    }

    const bool upgradePossible = selectionTourValide && money_ >= COUT_UPGRADE_TOUR;
    const SDL_Color couleurUpgrade = upgradePossible ? SDL_Color{76, 170, 95, 235} : SDL_Color{88, 92, 106, 220};
    const SDL_Color couleurUpgradeContour = upgradePossible ? SDL_Color{170, 235, 182, 255} : SDL_Color{140, 145, 160, 255};
    const SDL_Color couleurUpgradeTexte = upgradePossible ? SDL_Color{228, 255, 236, 255} : SDL_Color{158, 164, 178, 255};

    dessinerRectanglePlein(renderer_.get(), boutonUpgrade.x, boutonUpgrade.y, boutonUpgrade.w, boutonUpgrade.h, couleurUpgrade);
    SDL_SetRenderDrawColor(renderer_.get(), couleurUpgradeContour.r, couleurUpgradeContour.g, couleurUpgradeContour.b, couleurUpgradeContour.a);
    SDL_RenderDrawRect(renderer_.get(), &boutonUpgrade);
    dessinerTextePixel(renderer_.get(), "UPGRADE", boutonUpgrade.x + 8, boutonUpgrade.y + 9, 1, couleurUpgradeTexte);
    const int upgradeCoinX = boutonUpgrade.x + boutonUpgrade.w - 44;
    dessinerRectanglePlein(renderer_.get(), upgradeCoinX, boutonUpgrade.y + 10, 8, 5, SDL_Color{247, 223, 95, 255});
    dessinerRectanglePlein(renderer_.get(), upgradeCoinX + 1, boutonUpgrade.y + 11, 6, 1, SDL_Color{255, 248, 215, 255});
    dessinerNombre(renderer_.get(), COUT_UPGRADE_TOUR, upgradeCoinX + 11, boutonUpgrade.y + 7, 1, couleurUpgradeTexte);

    if (gameState_ != GameState::Playing) {
        SDL_SetRenderDrawBlendMode(renderer_.get(), SDL_BLENDMODE_BLEND);
        dessinerRectanglePlein(renderer_.get(), 0, 0, largeurFenetre, hauteurFenetre, SDL_Color{0, 0, 0, 165});

        std::string texteFin = "GAME OVER";
        SDL_Color couleurTexte{255, 88, 88, 255};
        if (gameState_ == GameState::Success) {
            texteFin = "SUCCESS";
            couleurTexte = SDL_Color{85, 235, 130, 255};
        } else if (gameState_ == GameState::Completed) {
            texteFin = "GAME COMPLETED";
            couleurTexte = SDL_Color{85, 235, 130, 255};
        }

        const int echelleTexte = 6;
        const int largeurTexte = largeurTextePixel(texteFin, echelleTexte);
        const int texteX = (largeurFenetre - largeurTexte) / 2;
        const int texteY = (hauteurFenetre / 2) - (4 * echelleTexte);
        dessinerTextePixel(renderer_.get(), texteFin, texteX, texteY, echelleTexte, couleurTexte);
    }

    if (modePause_) {
        SDL_SetRenderDrawBlendMode(renderer_.get(), SDL_BLENDMODE_BLEND);

        dessinerRectanglePlein(
            renderer_.get(),
            0,
            0,
            largeurFenetre,
            hauteurFenetre,
            SDL_Color{0, 0, 0, 140}
        );

        const std::string textePause = "PAUSE";
        const int echelleTexte = 5;
        const int largeurTexte = largeurTextePixel(textePause, echelleTexte);
        const int texteX = (largeurFenetre - largeurTexte) / 2;
        const int texteY = (hauteurFenetre / 2) - (4 * echelleTexte);

        dessinerTextePixel(
            renderer_.get(),
            textePause,
            texteX,
            texteY,
            echelleTexte,
            SDL_Color{245, 245, 245, 255}
        );
    }

    SDL_RenderPresent(renderer_.get());
}
