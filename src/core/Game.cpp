#include "Game.hpp"
// on inclut les headers des tours et ennemis
#include "enemies/ArmoredEnemy.h"
#include "enemies/FastEnemy.h"
#include "enemies/HeliEnemy.h"
#include "enemies/JetEnemy.h"
#include "enemies/RegularEnemy.h"
#include "enemies/StrongEnemy.h"
#include "towers/AntiairTower.h"
#include "towers/CannonTower.h"
#include "towers/FreezingTower.h"
#include "towers/SniperTower.h"
#include "towers/BasicTower.h"

//on inclut les fonctions utilitaires
#include <algorithm> 
#include <array>
#include <cctype>
#include <cstdint>
#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <string>
/*
 * Namespace anonyme utilisé pour :
 * - limiter la portée des constantes et fonctions à ce fichier
 * - éviter les conflits de noms dans le projet
 * - améliorer l'encapsulation
 */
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
constexpr int FAST_ENEMY_HP_BASE = 24; // les ennemis rapides ont moins de HP que les ennemis réguliers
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
constexpr float MULTIPLICATEUR_HP_PAR_VAGUE = 0.10f; // les ennemis gagnent 10% de HP en plus
constexpr float MULTIPLICATEUR_VITESSE_PAR_VAGUE = 0.03f; // les ennemis gagnent 3% de vitesse en plus par vague
constexpr float PORTEE_TOUR_BASE = 150.0f; //distance de tir de base des tours
constexpr int DEGATS_TOUR_BASE = 20;
constexpr float ATTACK_SPEED_TOUR_BASE = 2.0f;
constexpr float ROTATION_TOUR_BASE = 120.0f;
constexpr float PROJECTILE_SPEED_TOUR_BASE = 340.0f;

//Stats tour de base : portée 150px, dégâts 20, 2 tirs/s, rotation 120°/s, vitesse projectile 340px/s
constexpr TowerStats STATS_TOUR_BASE{
    PORTEE_TOUR_BASE,
    DEGATS_TOUR_BASE,
    ATTACK_SPEED_TOUR_BASE,
    ROTATION_TOUR_BASE,
    PROJECTILE_SPEED_TOUR_BASE};

// Tour SNIPER : portée 260px, dégâts 85, 0.74 tirs/s, rotation 55°/s, vitesse projectile 620px/s
constexpr TowerStats STATS_TOUR_SNIPER{260.0f, 85, 0.74f, 55.0f, 620.0f};

// Tour CANNON : portée 140px, dégâts 125, 0.62 tirs/s, rotation 45°/s, vitesse projectile 250px/s
constexpr TowerStats STATS_TOUR_CANNON{140.0f, 125, 0.62f, 45.0f, 250.0f};

// Tour FREEZING : portée 145px, dégâts 12, 1.05 tirs/s, rotation 85°/s, vitesse projectile 300px/s
constexpr TowerStats STATS_TOUR_FREEZING{145.0f, 12, 1.05f, 85.0f, 300.0f};

// Tour ANTIAIR : portée 200px, dégâts 45, 1.82 tirs/s, rotation 95°/s, vitesse projectile 420px/s
constexpr TowerStats STATS_TOUR_ANTIAIR{200.0f, 45, 1.82f, 95.0f, 420.0f};
// Coût des tours
constexpr int COUT_TOUR_BASIC = 40;
constexpr int COUT_TOUR_SNIPER = 60;
constexpr int COUT_TOUR_CANNON = 80;
constexpr int COUT_TOUR_FREEZING = 100;
constexpr int COUT_TOUR_ANTIAIR = 120;
constexpr int ARGENT_INITIAL_NIVEAU_1 = 40;
constexpr int ARGENT_INITIAL_NIVEAU_2 = 60;
constexpr float TEMPS_ENTRE_VAGUES_SECONDES = 3.0f;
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
constexpr int SHOP_BOUTON_UPGRADE_OFFSET_Y = SHOP_INFO_OFFSET_Y + 38;
constexpr int SHOP_BOUTON_UPGRADE_HAUTEUR = 28;
// Configuration des niveaux
constexpr float DUREE_NIVEAU_1_SECONDES = 120.0f;
constexpr int OBJECTIF_KILLS_NIVEAU_1 = 10; 
constexpr int OBJECTIF_KILLS_NIVEAU_2 = 20;
constexpr int OBJECTIF_KILLS_NIVEAU_3 = 30;
constexpr int OBJECTIF_KILLS_NIVEAU_4 = 40;
constexpr int NOMBRE_MAX_NIVEAUX = 4;
constexpr int BASE_HEALTH_PAR_NIVEAU = 20;
constexpr float DEGRES_VERS_RADIANS = 3.14159265f / 180.0f;

int largeurTextePixel(const std::string& texte, int echelle);
void dessinerTextePixel(SDL_Renderer* renderer, const std::string& texte, int x, int y, int echelle, SDL_Color couleur);

/*La fonction LevelConfig construit la configuration d'un niveau donné 
en fonction de son numéro. 
Elle définit les objectifs de kills, 
le nombre d'ennemis par vague, l'intervalle de spawn, 
les multiplicateurs de HP et de vitesse pour les ennemis, 
l'argent initial du joueur et 
le fichier de la carte à utiliser pour ce niveau.
*/
struct LevelConfig {
    float timerSeconds = DUREE_NIVEAU_1_SECONDES;
    int targetKills = OBJECTIF_KILLS_NIVEAU_1;
    int ennemisParVagueBase = ENNEMIS_PAR_VAGUE_BASE;
    int ennemisParVagueIncrement = 2;
    float spawnIntervalSeconds = INTERVALLE_SPAWN_SECONDES;
    float hpMultiplier = 1.0f;
    float speedMultiplier = 1.0f;
    int initialMoney = ARGENT_INITIAL_NIVEAU_1;
    std::string mapFile;
};
//TowerFactoryFn est un alias de type pour une fonction qui crée une tour.
using TowerFactoryFn = std::unique_ptr<Tower> (*)(float x, float y, const TowerStats& stats, SDL_Color color);

//Création de chaque type de tour à partir de sa configuration.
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
/*
TowerShopEntry est une structure qui représente une entrée dans le catalogue de tours du jeu.
Elle contient les informations suivantes :
- type : le type de tour (Basic, Sniper, Cannon, Freezing, Antiair)
- label : le nom affiché de la tour
- cost : le coût d'achat de la tour
- stats : les statistiques de la tour (portée, dégâts, vitesse d'attaque,   vitesse de rotation, vitesse du projectile)
- iconColor : la couleur de l'icône de la tour dans le shop
- factory : un pointeur vers une fonction qui crée une instance de la tour correspondante à partir de ses paramètres (position, stats, couleur) 
*/
struct TowerShopEntry {
    TowerType type = TowerType::Basic;
    const char* label = "BASIC";
    int cost = COUT_TOUR_BASIC;
    TowerStats stats{};
    SDL_Color iconColor{52, 122, 235, 255};
    TowerFactoryFn factory = creerBasicTower;
};

// on crée un catalogue de tours disponibles à l'achat dans le shop, avec leurs configurations respectives.
const std::array<TowerShopEntry, NOMBRE_TOURS_SHOP>& catalogueTours() {
    static const std::array<TowerShopEntry, NOMBRE_TOURS_SHOP> entries{
        TowerShopEntry{TowerType::Basic, "BASIC", COUT_TOUR_BASIC, STATS_TOUR_BASE, SDL_Color{52, 122, 235, 255}, creerBasicTower},
        TowerShopEntry{TowerType::Sniper, "SNIPER", COUT_TOUR_SNIPER, STATS_TOUR_SNIPER, SDL_Color{80, 190, 100, 255}, creerSniperTower},
        TowerShopEntry{TowerType::Cannon, "CANNON", COUT_TOUR_CANNON, STATS_TOUR_CANNON, SDL_Color{225, 74, 63, 255}, creerCannonTower},
        TowerShopEntry{TowerType::Freezing, "FREEZING", COUT_TOUR_FREEZING, STATS_TOUR_FREEZING, SDL_Color{79, 167, 255, 255}, creerFreezingTower},
        TowerShopEntry{TowerType::Antiair, "ANTIAIR", COUT_TOUR_ANTIAIR, STATS_TOUR_ANTIAIR, SDL_Color{94, 210, 220, 255}, creerAntiairTower}};
    return entries;
}
// La fonction trouverConfigTour parcourt le catalogue de tours pour trouver la configuration correspondant au type de tour demandé.
const TowerShopEntry* trouverConfigTour(TowerType type) {
    for (const TowerShopEntry& entry : catalogueTours()) {
        if (entry.type == type) {
            return &entry;
        }
    }

    return nullptr;
}
/*
La fonction construireConfigurationNiveau construit la configuration d'un niveau donné
 en fonction de son numéro.
Elle définit les objectifs de kills, le nombre d'ennemis par vague,
 l'intervalle de spawn, les multiplicateurs de HP et de vitesse pour les ennemis, 
 l'argent initial du joueur et le fichier de la carte à utiliser pour ce niveau.

*/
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
            config.initialMoney = ARGENT_INITIAL_NIVEAU_1;
            config.mapFile="cartes/Level1.txt";
            break;
        case 2:
            config.targetKills = OBJECTIF_KILLS_NIVEAU_2;
            config.ennemisParVagueBase = ENNEMIS_PAR_VAGUE_BASE + 10;
            config.ennemisParVagueIncrement = 4;
            config.spawnIntervalSeconds = 0.70f;
            config.hpMultiplier = 1.20f;
            config.speedMultiplier = 1.15f;
            config.initialMoney = ARGENT_INITIAL_NIVEAU_2;
            config.mapFile="cartes/Level2.txt";
            break;
        case 3:
            config.targetKills = OBJECTIF_KILLS_NIVEAU_3;
            config.ennemisParVagueBase = ENNEMIS_PAR_VAGUE_BASE + 14;
            config.ennemisParVagueIncrement = 5;
            config.spawnIntervalSeconds = 0.62f;
            config.hpMultiplier = 1.30f;
            config.speedMultiplier = 1.20f;
            config.initialMoney = ARGENT_INITIAL_NIVEAU_2;
            config.mapFile="cartes/Level3.txt";
            break;
        case 4:
            config.targetKills = OBJECTIF_KILLS_NIVEAU_4;
            config.ennemisParVagueBase = ENNEMIS_PAR_VAGUE_BASE + 18;
            config.ennemisParVagueIncrement = 6;
            config.spawnIntervalSeconds = 0.56f;
            config.hpMultiplier = 1.38f;
            config.speedMultiplier = 1.25f;
            config.initialMoney = ARGENT_INITIAL_NIVEAU_2;
            config.mapFile="cartes/Level4.txt";
            break;
        default:
            config.mapFile.clear();
            break;
    }

    return config;
}

// EnemyFactoryFn est un alias de type pour une fonction qui crée une tour.
using EnemyFactoryFn = std::shared_ptr<Enemy> (*)(float vitessePixelsParSeconde, int pointsDeVie, int reward);

//Création de chaque type d'ennemi à partir de sa configuration.
std::shared_ptr<Enemy> creerRegularEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward) {
    return std::make_shared<RegularEnemy>(vitessePixelsParSeconde, pointsDeVie, reward);
}

std::shared_ptr<Enemy> creerFastEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward) {
    return std::make_shared<FastEnemy>(vitessePixelsParSeconde, pointsDeVie, reward);
}

std::shared_ptr<Enemy> creerStrongEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward) {
    return std::make_shared<StrongEnemy>(vitessePixelsParSeconde, pointsDeVie, reward);
}

std::shared_ptr<Enemy> creerArmoredEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward) {
    return std::make_shared<ArmoredEnemy>(vitessePixelsParSeconde, pointsDeVie, reward);
}

std::shared_ptr<Enemy> creerHeliEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward) {
    return std::make_shared<HeliEnemy>(vitessePixelsParSeconde, pointsDeVie, reward);
}

std::shared_ptr<Enemy> creerJetEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward) {
    return std::make_shared<JetEnemy>(vitessePixelsParSeconde, pointsDeVie, reward);
}
/*
EnemyProfile est une structure qui représente le profil d'un type d'ennemi,
 elle contient les informations suivantes :
- baseHp : les points de vie de base de l'ennemi
- baseSpeed : la vitesse de base de l'ennemi en pixels par seconde
- reward : la récompense en argent donnée au joueur lorsqu'il tue cet ennemi
- factory : un pointeur vers une fonction qui crée une instance de l'ennemi correspondante à partir de ses paramètres (vitesse, points de vie, récompense)  
*/
struct EnemyProfile {
    int baseHp = 40;
    float baseSpeed = VITESSE_ENNEMI_BASE;
    int reward = 10;
    EnemyFactoryFn factory = creerRegularEnemy;
};

// Création de chaque profil d'ennemi avec ses caractéristiques respectives.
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
/*
profilEnnemiPourSpawn est une fonction qui détermine quel type d'ennemi doit être créé lors d'un spawn( apparition d'un ennemi sur la carte),
 en fonction du niveau actuel, de la vague actuelle et du nombre d'ennemis déjà spawnés dans cette vague.
Elle utilise les profils d'ennemis définis précédemment pour retourner le profil correspondant au type
*/
const EnemyProfile& profilEnnemiPourSpawn(int currentLevel, int currentWave, int enemiesSpawnedInWave) {
    const EnemyProfile& regular = profilRegularEnemy();
    const EnemyProfile& fast = profilFastEnemy();
    const EnemyProfile& strong = profilStrongEnemy();
    const EnemyProfile& armored = profilArmoredEnemy();
    const EnemyProfile& heli = profilHeliEnemy();
    const EnemyProfile& jet = profilJetEnemy();
// Les premiers niveaux et vagues ne contiennent que des ennemis réguliers pour permettre au joueur de s'adapter.
    if (currentLevel <= 1 || currentWave <= 0) {
        return regular;
    }
// À partir du niveau 2, on introduit progressivement des ennemis plus difficiles pour augmenter la difficulté et la variété du jeu.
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
// À partir du niveau 3, on introduit tous les types d'ennemis pour offrir un défi complet au joueur.
    if (currentLevel == 3) {
        if (currentWave <= 2) {
            return (enemiesSpawnedInWave % 3 == 0) ? fast : regular;
        }

        const int motif = enemiesSpawnedInWave % 8; 
        if (motif == 7) {
            return armored; // les ennemis blindés sont plus rares que les autres types
        }
        if (motif == 5) {
            return strong;// les ennemis résistants sont plus rares que les ennemis rapides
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
/*
couleurPourType est une fonction qui retourne la couleur associée à un type de tile (case) 
du jeu.
Elle utilise une structure de contrôle switch pour associer chaque type de tile à une couleur spécifique,
ce qui permet de différencier visuellement les différents types de tiles sur la carte du jeu.

*/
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
// couleurPourBarreDeVie est une fonction qui retourne la couleur à utiliser pour la barre de vie d'un ennemi en fonction du ratio de sa vie restante.
SDL_Color couleurPourBarreDeVie(float ratio) {
    if (ratio > 0.6f) {
        return SDL_Color{52, 199, 89, 255};
    }
    if (ratio >= 0.3f) {
        return SDL_Color{255, 159, 10, 255};
    }
    return SDL_Color{255, 69, 58, 255};
}
/*
dessinerRectanglePlein est une fonction utilitaire qui dessine un rectangle plein de la couleur spécifiée à l'aide du renderer SDL.
Elle prend en paramètres le renderer SDL, les coordonnées x et y du coin supérieur gauche du rectangle
*/
void dessinerRectanglePlein(SDL_Renderer* renderer, int x, int y, int largeur, int hauteur, SDL_Color couleur) {
    if (largeur <= 0 || hauteur <= 0) {
        return;
    }

    SDL_SetRenderDrawColor(renderer, couleur.r, couleur.g, couleur.b, couleur.a);
    SDL_Rect rectangle{x, y, largeur, hauteur};
    SDL_RenderFillRect(renderer, &rectangle);
}
/*
dessinerCoeur est une fonction utilitaire qui dessine un cœur pixelisé à l'aide du renderer SDL.
Elle utilise un motif de caractères pour représenter la forme du cœur, où '1' indique les pixels à dessiner et '0' les pixels à laisser vides. La fonction parcourt ce motif et dessine des rectangles pleins pour chaque pixel correspondant à '1', en utilisant la
*/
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
/*
dessinerChiffre7Segments est une fonction utilitaire qui dessine un chiffre de 0 à 9 
en utilisant un style de 7 segments à l'aide du renderer SDL.
Elle utilise un tableau de masques pour déterminer quels segments doivent
 être dessinés pour chaque chiffre, et une fonction lambda pour dessiner chaque segment 
 en fonction de son état (allumé ou éteint). Les segments sont dessinés en utilisant 
 des rectangles pleins de la couleur spécifiée, et leur position et taille 
 sont calculées en fonction de l'échelle donnée.

*/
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
/*
Le dessin des segments est basé sur la position et la taille de chaque segment  
 dans un affichage à 7 segments classique :
- Segment a : en haut horizontal
- Segment b : en haut à droite vertical
- Segment c : en bas à droite vertical      
*/
    segment(0x01, epaisseur, 0, longueur, epaisseur);                                   // a
    segment(0x02, epaisseur + longueur, epaisseur, epaisseur, longueur);                // b
    segment(0x04, epaisseur + longueur, (2 * epaisseur) + longueur, epaisseur, longueur); // c
    segment(0x08, epaisseur, (2 * epaisseur) + (2 * longueur), longueur, epaisseur);    // d
    segment(0x10, 0, (2 * epaisseur) + longueur, epaisseur, longueur);                  // e
    segment(0x20, 0, epaisseur, epaisseur, longueur);                                    // f
    segment(0x40, epaisseur, epaisseur + longueur, longueur, epaisseur);                // g
}
/*
dessinerNombre est une fonction utilitaire qui dessine un nombre entier en utilisant 
des chiffres à 7 segments à l'aide du renderer SDL.
Elle convertit le nombre en une chaîne de caractères, 
puis dessine chaque chiffre en utilisant la fonction dessinerChiffre7Segments,
 en espaçant les chiffres de manière appropriée en fonction de l'échelle donnée. 
 La fonction gère également les nombres négatifs en affichant un zéro à la place 
 du signe négatif, et utilise la couleur spécifiée pour dessiner les chiffres.  
*/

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
/*
motifLettre est une fonction qui retourne un motif de caractères représentant  
une lettre spécifique,
 où chaque chaîne de caractères dans le tableau correspond à une ligne du motif, 
 et chaque caractère '1' ou '0' indique si un pixel doit être dessiné ou non pour 
 former la lettre.  

*/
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
    static constexpr std::array<const char*, 7> motifY{
        "10001", "10001", "01010", "00100", "00100", "00100", "00100"};
    static constexpr std::array<const char*, 7> motifEspace{
        "00000", "00000", "00000", "00000", "00000", "00000", "00000"};
/*
la fonction motifLettre utilise une structure de contrôle switch pour 
associer chaque caractère à son motif de pixels correspondant, 
ce qui permet de dessiner les lettres en utilisant des motifs de pixels définis à l'avance.    

*/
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
        case 'Y':
            return motifY;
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
/*
run est la boucle principale du jeu, qui gère le déroulement du jeu 
tant que celui-ci est en cours d'exécution.
Elle commence par vérifier si le jeu a été correctement initialisé,
 puis entre dans une boucle qui continue tant que le jeu est en cours d'exécution.
À chaque itération de la boucle, elle traite les événements utilisateur (comme les entrées clavier et souris) 
en appelant la fonction processEvents(). 
Si cette fonction retourne false, cela signifie que le joueur a demandé à quitter le jeu,  
*/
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

        if (event.type == SDL_KEYDOWN) {
            if (!handleInput(event.key)) {
                return false;
            }
            continue;
        }

        if (isPaused_) {
            continue;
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
                selectedTowerType_ = toursShop[i].type;
                selectedTowerIndex_ = -1;
                if (money_ >= toursShop[i].cost) {
                    modePlacementTour_ = true;
                } else {
                    modePlacementTour_ = false;
                    afficherMessageStatut("NOT ENOUGH MONEY");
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
                    if (indexSelectionne < towers_.size() && towers_[indexSelectionne]) {
                        const int coutUpgrade = towers_[indexSelectionne]->getUpgradeCost();
                        if (money_ >= coutUpgrade) {
                            towers_[indexSelectionne]->upgrade();
                            money_ -= coutUpgrade;
                        } else {
                            afficherMessageStatut("NOT ENOUGH MONEY");
                        }
                    }
                    continue;
                }
            }

            //clic sur tour deja placer affiche niveau et prix pour nouvelle upgrade 
            const int indexTourCliquee = indexTourDepuisPointEcran(event.button.x, event.button.y);
            if (indexTourCliquee >= 0) {
                if (indexTourCliquee == selectedTowerIndex_
                    && static_cast<std::size_t>(indexTourCliquee) < towers_.size()
                    && towers_[static_cast<std::size_t>(indexTourCliquee)]) {
                    towers_[static_cast<std::size_t>(indexTourCliquee)]->cycleTargetingMode();
                    afficherMessageStatut(
                        std::string("TARGET ")
                        + towers_[static_cast<std::size_t>(indexTourCliquee)]->getTargetingModeLabel());
                } else {
                    selectedTowerIndex_ = indexTourCliquee;
                }
                continue;
            }

            selectedTowerIndex_ = -1;
        }
    }

    return true;
}
/*
handleInput est une fonction qui gère les entrées clavier du joueur pour contrôler le jeu.
Elle vérifie d'abord si la touche est une répétition (lorsqu'une touche est maintenue enfoncée)
auquel cas elle ignore l'entrée pour éviter des actions répétées non désirées. 
Ensuite, elle traite différentes touches pour permettre au joueur de sélectionner des tours 
à construire, de naviguer sur la carte, de placer des tours, de mettre le jeu en pause, 
et d'afficher des messages de statut en fonction de l'action effectuée. Par exemple, 
les touches numériques permettent de sélectionner différents types de tours, 
les flèches permettent de déplacer la sélection sur la carte, et la barre d'espace 
met le jeu en pause. La touche 'B' est utilisée pour           
*/
bool Game::handleInput(const SDL_KeyboardEvent& keyEvent) {
    if (keyEvent.repeat != 0) {
        return true;
    }

    const SDL_Scancode touche = keyEvent.keysym.scancode;
    if (touche == SDL_SCANCODE_ESCAPE) {
        return false;
    }

    if (isPaused_) {
        if (touche == SDL_SCANCODE_SPACE) {
            isPaused_ = false;
        }
        return true;
    }

    if (gameState_ != GameState::Playing) {
        return true;
    }

    auto selectionnerTour = [this](TowerType type) {
        selectedTowerType_ = type;
        selectedTowerIndex_ = -1;

        const TowerShopEntry* configTour = trouverConfigTour(type);
        modePlacementTour_ = configTour != nullptr && money_ >= configTour->cost;
        if (configTour != nullptr && money_ < configTour->cost) {
            afficherMessageStatut("NOT ENOUGH MONEY");
        }
    };

    switch (touche) {
        case SDL_SCANCODE_1:
            selectionnerTour(TowerType::Basic);
            break;
        case SDL_SCANCODE_2:
            selectionnerTour(TowerType::Sniper);
            break;
        case SDL_SCANCODE_3:
            selectionnerTour(TowerType::Cannon);
            break;
        case SDL_SCANCODE_4:
            selectionnerTour(TowerType::Freezing);
            break;
        case SDL_SCANCODE_5:
            selectionnerTour(TowerType::Antiair);
            break;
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
        case SDL_SCANCODE_P:
            PlacementTrouClavier();
            break;
        case SDL_SCANCODE_SPACE:
            isPaused_ = true;
            break;
        case SDL_SCANCODE_B: {
            const TowerShopEntry* configTourSelectionnee = trouverConfigTour(selectedTowerType_);
            if (modePlacementTour_) {
                modePlacementTour_ = false;
            } else if (configTourSelectionnee != nullptr && money_ >= configTourSelectionnee->cost) {
                selectedTowerIndex_ = -1;
                modePlacementTour_ = true;
            } else if (configTourSelectionnee != nullptr) {
                afficherMessageStatut("NOT ENOUGH MONEY");
            }
            break;
        }
        default:
            break;
    }

    return true;
}
/*
loadLevel est une fonction qui charge la configuration d'un niveau spécifique 
du jeu en fonction du numéro de niveau fourni.
Elle vérifie d'abord si le numéro de niveau est valide, puis construit 
la configuration du niveau en appelant la fonction construireConfigurationNiveau.
 Si la configuration est valide, elle initialise les différentes

*/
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
    money_ = std::max(0, config.initialMoney);
    baseHealth_ = BASE_HEALTH_PAR_NIVEAU;
    currentWave_ = 0;
    enemiesToSpawn_ = 0;
    spawnTimer_ = 0.0f;
    timeBetweenWaves_ = TEMPS_ENTRE_VAGUES_SECONDES;
    waveTimer_ = timeBetweenWaves_;
    enemiesSpawnedInWave_ = 0;
    waveEnCours_ = false;
    modePlacementTour_ = false;
    selectedTowerType_ = TowerType::Basic;
    selectedTowerIndex_ = -1;
    sourisConnue_ = false;
    sourisX_ = 0;
    sourisY_ = 0;
    messageStatut_.clear();
    messageStatutTimer_ = 0.0f;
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

    std::cout << "Niveau " << currentLevel_
              << " charge (" << enemiesToKillObjective_
              << " kills en " << static_cast<int>(levelTimerSeconds_)
              << " secondes). Premiere vague automatique au demarrage.\n";
}
/*
update est la fonction principale de mise à jour du jeu qui est appelée à 
chaque itération de la boucle de jeu.
Elle prend en paramètre le temps écoulé depuis la dernière mise à jour (deltaTime)
 et effectue plusieurs opérations pour faire avancer le jeu :
- Met à jour le message de statut en fonction du temps restant.
- Met à jour le timer du niveau pour gérer la limite de temps du niveau.
- Gère les vagues d'ennemis, en lançant de nouvelles vagues lorsque nécessaire 
et en gérant le temps entre les vagues.
*/
void Game::update(float deltaTime) {
    if (gameState_ != GameState::Playing) {
        return;
    }

    if (isPaused_) {
        return;
    }

    mettreAJourMessageStatut(deltaTime);
    mettreAJourTimerNiveau(deltaTime);
    mettreAJourVagues(deltaTime);
    mettreAJourEnnemis(deltaTime);
    appliquerDegatsBaseSurArrivees();
    mettreAJourToursEtProjectiles(deltaTime);
    nettoyerProjectilesInactifs();
    nettoyerEnnemisMortsEtRecompenses();

    if (verifierTransitionsFinPartie()) {
        return;
    }
}

void Game::mettreAJourTimerNiveau(float deltaTime) {
    if (deltaTime > 0.0f) {
        levelTimerSeconds_ = std::max(0.0f, levelTimerSeconds_ - deltaTime);
    }
}

void Game::afficherMessageStatut(const std::string& message, float dureeSecondes) {
    messageStatut_ = message;
    messageStatutTimer_ = std::max(0.0f, dureeSecondes);
}

void Game::mettreAJourMessageStatut(float deltaTime) {
    if (messageStatutTimer_ <= 0.0f || deltaTime <= 0.0f) {
        return;
    }

    messageStatutTimer_ = std::max(0.0f, messageStatutTimer_ - deltaTime);
    if (messageStatutTimer_ <= 0.0f) {
        messageStatut_.clear();
    }
}

void Game::mettreAJourVagues(float deltaTime) {
    if (deltaTime <= 0.0f) {
        return;
    }

    if (waveEnCours_) {
        if (enemiesToSpawn_ > 0) {
            spawnTimer_ += deltaTime;
            essayerSpawnEnnemi();
        }

        if (enemiesToSpawn_ == 0 && enemies_.empty()) {
            waveEnCours_ = false;
            waveTimer_ = 0.0f;
            std::cout << "Wave Complete - prochaine vague automatique dans "
                      << static_cast<int>(timeBetweenWaves_) << " secondes.\n";
        }
        return;
    }

    waveTimer_ += deltaTime;
    if (waveTimer_ >= timeBetweenWaves_) {
        waveTimer_ = 0.0f;
        lancerVagueSuivante();
    }
}

void Game::mettreAJourEnnemis(float deltaTime) {
    for (const auto& enemy : enemies_) {
        if (enemy) {
            enemy->update(deltaTime);
        }
    }
}

void Game::appliquerDegatsBaseSurArrivees() {
    for (const auto& enemy : enemies_) {
        if (!enemy) {
            continue;
        }

        if (enemy->getState() == EnemyState::Alive && enemy->estArrive()) {
            baseHealth_ = std::max(0, baseHealth_ - 1);
            enemy->marquerCommeMort();
        }
    }
}

void Game::mettreAJourToursEtProjectiles(float deltaTime) {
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
}
/*
nettoyerProjectilesInactifs est une fonction qui supprime les projectiles 
qui ne sont plus actifs du jeu.
Elle utilise la fonction std::remove_if pour parcourir la liste des projectiles 
et supprimer ceux qui sont soit des pointeurs nuls, soit des projectiles qui ne sont
 plus actifs (ceux pour lesquels la méthode estActif() retourne false). 
Après avoir identifié les projectiles à supprimer, elle utilise la fonction 
erase pour les retirer de la liste des projectiles du jeu.

*/
void Game::nettoyerProjectilesInactifs() {
    projectiles_.erase(
        std::remove_if(
            projectiles_.begin(),
            projectiles_.end(),
            [](const std::unique_ptr<Projectile>& projectile) {
                return !projectile || !projectile->estActif();
            }),
        projectiles_.end());
}

void Game::nettoyerEnnemisMortsEtRecompenses() {
    enemies_.erase(
        std::remove_if(
            enemies_.begin(),
            enemies_.end(),
            [this](const std::shared_ptr<Enemy>& enemy) {
                if (!enemy) {
                    return true;
                }

                if (enemy->getState() != EnemyState::Dead) {
                    return false;
                }

                if (!enemy->estArrive() && !enemy->estRecompenseDonnee()) {
                    money_ += enemy->getReward();
                    ++enemiesKilled_;
                    enemy->marquerRecompenseDonnee();
                }

                return true;
            }),
        enemies_.end());
}

bool Game::verifierTransitionsFinPartie() {
    if (enemiesKilled_ >= enemiesToKillObjective_) {
        if (currentLevel_ < NOMBRE_MAX_NIVEAUX) {
            const int prochainNiveau = currentLevel_ + 1;
            std::cout << "SUCCESS - passage au niveau " << prochainNiveau << ".\n";
            loadLevel(prochainNiveau);
        } else {
            terminerPartie(GameState::Completed);
            std::cout << "GAME COMPLETED\n";
        }
        return true;
    }

    if (baseHealth_ <= 0) {
        terminerPartie(GameState::Failed);
        std::cout << "GAME OVER\n";
        return true;
    }

    if (levelTimerSeconds_ <= 0.0f && enemiesKilled_ < enemiesToKillObjective_) {
        terminerPartie(GameState::Failed);
        std::cout << "GAME OVER\n";
        return true;
    }

    return false;
}

void Game::terminerPartie(GameState nouvelEtat) {
    if (nouvelEtat == GameState::Playing) {
        return;
    }

    gameState_ = nouvelEtat;
    waveEnCours_ = false;
    enemiesToSpawn_ = 0;
    spawnTimer_ = 0.0f;
    waveTimer_ = 0.0f;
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
    waveTimer_ = 0.0f;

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

    std::shared_ptr<Enemy> enemy = profile.factory(vitesseEnnemi, pointsDeVie, profile.reward);
    enemy->setChemin(cheminEnnemis_, TAILLE_CASE);
    enemies_.push_back(enemy);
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
    const TowerShopEntry* configTour = trouverConfigTour(selectedTowerType_);
    if (!modePlacementTour_ || configTour == nullptr) {
        return;
    }

    if (money_ < configTour->cost) {
        afficherMessageStatut("NOT ENOUGH MONEY");
        modePlacementTour_ = false;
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
        const std::size_t indexSelectionne = static_cast<std::size_t>(selectedTowerIndex_);
        if (indexSelectionne < towers_.size() && towers_[indexSelectionne]) {
            const int coutUpgrade = towers_[indexSelectionne]->getUpgradeCost();
            if (money_ >= coutUpgrade) {
                towers_[indexSelectionne]->upgrade();
                money_ -= coutUpgrade;
            } else {
                afficherMessageStatut("NOT ENOUGH MONEY");
            }
        }
        return;
    }

    // si ya pas de tour alors on place normal
    const TowerShopEntry* configTour = trouverConfigTour(selectedTowerType_);
    if (!modePlacementTour_ || configTour == nullptr) {
        return;
    }

    if (money_ < configTour->cost) {
        afficherMessageStatut("NOT ENOUGH MONEY");
        modePlacementTour_ = false;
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

    if (selectedTowerIndex_ >= static_cast<int>(towers_.size())) {
        selectedTowerIndex_ = -1;
    }

    renderGrilleEtSelection(origineX, origineY, nbColonnes, nbLignes);
    renderPreviewPlacement(origineX, origineY);
    renderTours(origineX, origineY);
    renderEnnemis(origineX, origineY);
    renderProjectiles(origineX, origineY);
    renderHudSuperieur(largeurFenetre, zoneShop);
    renderMessagePlacementInitial(largeurFenetre, zoneShop);
    renderMessageStatut(largeurFenetre, zoneShop);
    renderShop(zoneShop);
    renderOverlayFinPartie(largeurFenetre, hauteurFenetre);
    renderOverlayPause(largeurFenetre, hauteurFenetre);

    SDL_RenderPresent(renderer_.get());
}

void Game::renderGrilleEtSelection(int origineX, int origineY, int nbColonnes, int nbLignes) {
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

    SDL_Rect caseCurseur{
        origineX + (ColonnecarteSelec_ * TAILLE_CASE),
        origineY + (LignecarteSelec_ * TAILLE_CASE),
        TAILLE_CASE,
        TAILLE_CASE};
    SDL_SetRenderDrawColor(renderer_.get(), 255, 255, 255, 255);
    SDL_RenderDrawRect(renderer_.get(), &caseCurseur);
}

void Game::renderPreviewPlacement(int origineX, int origineY) {
    if (!modePlacementTour_ || !sourisConnue_) {
        return;
    }

    int colonneCible = 0;
    int ligneCible = 0;
    if (!convertirSourisEnCase(sourisX_, sourisY_, colonneCible, ligneCible)) {
        return;
    }

    const TowerShopEntry* configTourSelectionnee = trouverConfigTour(selectedTowerType_);
    const int coutTourSelectionnee = (configTourSelectionnee != nullptr) ? configTourSelectionnee->cost : std::numeric_limits<int>::max();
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

void Game::renderTours(int origineX, int origineY) {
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

        const int centreTourX = origineX + static_cast<int>(tower->getX());
        const int centreTourY = origineY + static_cast<int>(tower->getY());
        const int largeurLabelNiveau = 6 + largeurNombre7Segments(tower->getLevel(), 1) + 2;
        const int labelNiveauX = centreTourX - (largeurLabelNiveau / 2);
        const int labelNiveauY = std::max(2, rectangleTour.y - 11);
        dessinerRectanglePlein(
            renderer_.get(),
            labelNiveauX - 3,
            labelNiveauY - 2,
            largeurLabelNiveau + 6,
            11,
            SDL_Color{10, 14, 22, 185});
        dessinerTextePixel(renderer_.get(), "L", labelNiveauX, labelNiveauY, 1, SDL_Color{220, 230, 245, 255});
        dessinerNombre(
            renderer_.get(),
            tower->getLevel(),
            labelNiveauX + 8,
            labelNiveauY - 1,
            1,
            SDL_Color{247, 223, 95, 255});

        const float angleTour = tower->getFacingAngleDegrees() * DEGRES_VERS_RADIANS;
        const float directionX = std::cos(angleTour);
        const float directionY = std::sin(angleTour);
        const float longueurCanon = std::clamp(
            tower->getRange() * 0.18f,
            static_cast<float>((TAILLE_TOUR / 2) + 6),
            static_cast<float>(TAILLE_CASE * 2));
        const int canonX = centreTourX + static_cast<int>(std::round(directionX * longueurCanon));
        const int canonY = centreTourY + static_cast<int>(std::round(directionY * longueurCanon));
        const float normaleX = -directionY;
        const float normaleY = directionX;
        SDL_SetRenderDrawColor(renderer_.get(), 242, 247, 255, 255);
        for (int offset = -1; offset <= 1; ++offset) {
            const int departX = centreTourX + static_cast<int>(std::round(normaleX * static_cast<float>(offset)));
            const int departY = centreTourY + static_cast<int>(std::round(normaleY * static_cast<float>(offset)));
            const int arriveeX = canonX + static_cast<int>(std::round(normaleX * static_cast<float>(offset)));
            const int arriveeY = canonY + static_cast<int>(std::round(normaleY * static_cast<float>(offset)));
            SDL_RenderDrawLine(renderer_.get(), departX, departY, arriveeX, arriveeY);
        }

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
}

void Game::renderEnnemis(int origineX, int origineY) {
    for (const auto& enemy : enemies_) {
        if (!enemy || !enemy->estActif()) {
            continue;
        }

        const int ennemiX = origineX + static_cast<int>(enemy->getX()) - (TAILLE_ENNEMI / 2);
        const int ennemiY = origineY + static_cast<int>(enemy->getY()) - (TAILLE_ENNEMI / 2);

        if (enemy->estVivant()) {
            enemy->renderAlive(renderer_.get(), ennemiX, ennemiY, TAILLE_ENNEMI);

            const int barreX = ennemiX + ((TAILLE_ENNEMI - LARGEUR_BARRE_VIE) / 2);
            const int barreY = ennemiY - 9;
            const float ratioVie = std::clamp(enemy->getRatioVie(), 0.0f, 1.0f);
            const int largeurVie = static_cast<int>(ratioVie * static_cast<float>(LARGEUR_BARRE_VIE));

            dessinerRectanglePlein(renderer_.get(), barreX, barreY, LARGEUR_BARRE_VIE, HAUTEUR_BARRE_VIE, SDL_Color{45, 45, 55, 255});
            dessinerRectanglePlein(renderer_.get(), barreX, barreY, largeurVie, HAUTEUR_BARRE_VIE, couleurPourBarreDeVie(ratioVie));

            const int centreEnnemiX = origineX + static_cast<int>(enemy->getX());
            const int centreEnnemiY = origineY + static_cast<int>(enemy->getY());
            const float angleEnnemi = enemy->getFacingAngleDegrees() * DEGRES_VERS_RADIANS;
            const int longueurDirection = (TAILLE_ENNEMI / 2) + 3;
            const int nezX = centreEnnemiX + static_cast<int>(std::cos(angleEnnemi) * static_cast<float>(longueurDirection));
            const int nezY = centreEnnemiY + static_cast<int>(std::sin(angleEnnemi) * static_cast<float>(longueurDirection));
            const SDL_Color couleurDirection = enemy->estVolant() ? SDL_Color{190, 230, 255, 255} : SDL_Color{255, 239, 175, 255};
            SDL_SetRenderDrawColor(renderer_.get(), couleurDirection.r, couleurDirection.g, couleurDirection.b, couleurDirection.a);
            SDL_RenderDrawLine(renderer_.get(), centreEnnemiX, centreEnnemiY, nezX, nezY);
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
}

void Game::renderProjectiles(int origineX, int origineY) {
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
}

void Game::renderHudSuperieur(int largeurFenetre, const SDL_Rect& zoneShop) {
    dessinerCoeur(renderer_.get(), 16, 14, 3);
    dessinerNombre(renderer_.get(), baseHealth_, 46, 16, 2, SDL_Color{245, 245, 245, 255});

    dessinerRectanglePlein(renderer_.get(), 124, 18, 14, 10, SDL_Color{247, 223, 95, 255});
    dessinerRectanglePlein(renderer_.get(), 126, 20, 10, 2, SDL_Color{255, 248, 215, 255});
    dessinerNombre(renderer_.get(), money_, 146, 16, 2, SDL_Color{247, 223, 95, 255});

    constexpr int ECHELLE_TIMER = 2;
    constexpr int LARGEUR_CHIFFRE_TIMER = 6 * ECHELLE_TIMER;
    constexpr int ESPACE_TIMER = 2 * ECHELLE_TIMER;
    constexpr int LARGEUR_DEUX_POINTS_TIMER = 2 * ECHELLE_TIMER;
    const int largeurTimer = (4 * LARGEUR_CHIFFRE_TIMER) + (3 * ESPACE_TIMER) + LARGEUR_DEUX_POINTS_TIMER;
    const int timerX = (largeurFenetre - largeurTimer) / 2;
    const int timerY = 16;
    dessinerTimerMMSS(renderer_.get(), levelTimerSeconds_, timerX, timerY, ECHELLE_TIMER, SDL_Color{245, 245, 245, 255});

    const int largeurKills = largeurCompteurKillsPixel(enemiesKilled_, enemiesToKillObjective_, ECHELLE_TIMER);
    const int limiteDroiteKills = std::max(12, zoneShop.x - 12 - largeurKills);
    int killsX = timerX + largeurTimer + 16;
    killsX = std::clamp(killsX, 12, limiteDroiteKills);
    dessinerCompteurKills(renderer_.get(), enemiesKilled_, enemiesToKillObjective_, killsX, timerY, ECHELLE_TIMER);

    constexpr int ECHELLE_INFO_VAGUE = 1;
    const int infoVagueY = timerY + 30;
    const int vagueAffichee = waveEnCours_ ? currentWave_ : currentWave_ + 1;
    dessinerTextePixel(renderer_.get(), "VAGUE", 16, infoVagueY, ECHELLE_INFO_VAGUE, SDL_Color{205, 214, 232, 255});
    dessinerNombre(renderer_.get(), std::max(1, vagueAffichee), 55, infoVagueY - 1, ECHELLE_INFO_VAGUE, SDL_Color{240, 244, 252, 255});

    if (!waveEnCours_) {
        constexpr const char* LABEL_PROCHAINE_VAGUE = "PROCHAINE VAGUE DANS";
        const float secondesRestantes = std::max(0.0f, timeBetweenWaves_ - waveTimer_);
        const int totalDixiemes = std::max(0, static_cast<int>(std::ceil(secondesRestantes * 10.0f)));
        const int secondes = totalDixiemes / 10;
        const int dixieme = totalDixiemes % 10;
        const int labelX = 108;
        const int labelLargeur = largeurTextePixel(LABEL_PROCHAINE_VAGUE, ECHELLE_INFO_VAGUE);
        int valeurX = labelX + labelLargeur + 8;

        dessinerTextePixel(
            renderer_.get(),
            LABEL_PROCHAINE_VAGUE,
            labelX,
            infoVagueY,
            ECHELLE_INFO_VAGUE,
            SDL_Color{180, 190, 208, 255});
        dessinerNombre(renderer_.get(), secondes, valeurX, infoVagueY - 1, ECHELLE_INFO_VAGUE, SDL_Color{240, 244, 252, 255});

        valeurX += largeurNombre7Segments(secondes, ECHELLE_INFO_VAGUE) + 3;
        dessinerRectanglePlein(renderer_.get(), valeurX, infoVagueY + 8, 2, 2, SDL_Color{240, 244, 252, 255});
        valeurX += 5;
        dessinerNombre(renderer_.get(), dixieme, valeurX, infoVagueY - 1, ECHELLE_INFO_VAGUE, SDL_Color{240, 244, 252, 255});
        valeurX += largeurNombre7Segments(dixieme, ECHELLE_INFO_VAGUE) + 4;
        dessinerTextePixel(renderer_.get(), "S", valeurX, infoVagueY, ECHELLE_INFO_VAGUE, SDL_Color{180, 190, 208, 255});
    }
}

void Game::renderMessagePlacementInitial(int largeurFenetre, const SDL_Rect& zoneShop) {
    if (gameState_ != GameState::Playing || !towers_.empty()) {
        return;
    }

    constexpr const char* MESSAGE_PLACEMENT = "Achetez et placez une tour pour commencer";
    constexpr int MARGE_X = 12;
    const int largeurDisponible = std::max(120, zoneShop.x - (2 * MARGE_X));
    const int echelle = largeurTextePixel(MESSAGE_PLACEMENT, 2) <= largeurDisponible ? 2 : 1;
    const int largeurMessage = largeurTextePixel(MESSAGE_PLACEMENT, echelle);
    const int hauteurMessage = 7 * echelle;
    const int messageX = std::max(MARGE_X, ((zoneShop.x - largeurMessage) / 2));
    const int messageY = 50;

    const SDL_Rect fondMessage{
        std::max(0, messageX - 10),
        messageY - 8,
        std::min(largeurFenetre, largeurMessage + 20),
        hauteurMessage + 16};

    dessinerRectanglePlein(
        renderer_.get(),
        fondMessage.x,
        fondMessage.y,
        fondMessage.w,
        fondMessage.h,
        SDL_Color{10, 14, 22, 185});
    SDL_SetRenderDrawColor(renderer_.get(), 180, 215, 255, 230);
    SDL_RenderDrawRect(renderer_.get(), &fondMessage);
    dessinerTextePixel(renderer_.get(), MESSAGE_PLACEMENT, messageX, messageY, echelle, SDL_Color{238, 245, 255, 255});
}

void Game::renderMessageStatut(int largeurFenetre, const SDL_Rect& zoneShop) {
    if (messageStatut_.empty() || messageStatutTimer_ <= 0.0f) {
        return;
    }

    constexpr int MARGE_X = 12;
    const int largeurDisponible = std::max(120, zoneShop.x - (2 * MARGE_X));
    const int echelle = largeurTextePixel(messageStatut_, 2) <= largeurDisponible ? 2 : 1;
    const int largeurMessage = largeurTextePixel(messageStatut_, echelle);
    const int hauteurMessage = 7 * echelle;
    const int messageX = std::max(MARGE_X, ((zoneShop.x - largeurMessage) / 2));
    const int messageY = 78;

    const SDL_Rect fondMessage{
        std::max(0, messageX - 10),
        messageY - 8,
        std::min(largeurFenetre, largeurMessage + 20),
        hauteurMessage + 16};

    dessinerRectanglePlein(
        renderer_.get(),
        fondMessage.x,
        fondMessage.y,
        fondMessage.w,
        fondMessage.h,
        SDL_Color{38, 12, 18, 205});
    SDL_SetRenderDrawColor(renderer_.get(), 255, 145, 145, 235);
    SDL_RenderDrawRect(renderer_.get(), &fondMessage);
    dessinerTextePixel(renderer_.get(), messageStatut_, messageX, messageY, echelle, SDL_Color{255, 226, 226, 255});
}

void Game::renderShop(const SDL_Rect& zoneShop) {
    const auto& toursShop = catalogueTours();
    const auto casesAchatTours = calculerCasesAchatTours();
    const SDL_Rect boutonUpgrade = calculerBoutonUpgrade();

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
        const bool estTypeSelectionne = selectedTowerType_ == tour.type;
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
    const TowerShopEntry* tourSelectionnee = trouverConfigTour(selectedTowerType_);
    int coutUpgrade = 0;
    if (selectionTourValide) {
        const std::size_t indexSelectionne = static_cast<std::size_t>(selectedTowerIndex_);
        coutUpgrade = towers_[indexSelectionne]->getUpgradeCost();

        dessinerTextePixel(renderer_.get(), "LEVEL", zoneShop.x + SHOP_CASE_OFFSET_X, infoY, 1, SDL_Color{205, 214, 232, 255});
        const int levelTour = towers_[indexSelectionne]->getLevel();
        dessinerNombre(renderer_.get(), levelTour, zoneShop.x + SHOP_CASE_OFFSET_X + 42, infoY - 1, 1, SDL_Color{240, 244, 252, 255});

        const int xpY = infoY + 12;
        dessinerTextePixel(renderer_.get(), "XP", zoneShop.x + SHOP_CASE_OFFSET_X, xpY, 1, SDL_Color{205, 214, 232, 255});
        const int xpTour = towers_[indexSelectionne]->getExperience();
        const int xpPalier = towers_[indexSelectionne]->getExperienceToNextLevel();
        const int xpValeurX = zoneShop.x + SHOP_CASE_OFFSET_X + 24;
        dessinerNombre(renderer_.get(), xpTour, xpValeurX, xpY - 1, 1, SDL_Color{205, 233, 255, 255});
        const int slashX = xpValeurX + largeurNombre7Segments(xpTour, 1) + 2;
        dessinerSlash7Segments(renderer_.get(), slashX, xpY, 1, SDL_Color{165, 182, 210, 255});
        dessinerNombre(renderer_.get(), xpPalier, slashX + 8, xpY - 1, 1, SDL_Color{165, 182, 210, 255});

        const int targetY = infoY + 24;
        dessinerTextePixel(renderer_.get(), "TARGET", zoneShop.x + SHOP_CASE_OFFSET_X, targetY, 1, SDL_Color{205, 214, 232, 255});
        dessinerTextePixel(
            renderer_.get(),
            towers_[indexSelectionne]->getTargetingModeLabel(),
            zoneShop.x + SHOP_CASE_OFFSET_X + 54,
            targetY,
            1,
            SDL_Color{240, 244, 252, 255});
    } else {
        dessinerTextePixel(renderer_.get(), "TYPE", zoneShop.x + SHOP_CASE_OFFSET_X, infoY, 1, SDL_Color{205, 214, 232, 255});
        dessinerTextePixel(
            renderer_.get(),
            tourSelectionnee != nullptr ? tourSelectionnee->label : "BASIC",
            zoneShop.x + SHOP_CASE_OFFSET_X + 42,
            infoY,
            1,
            SDL_Color{240, 244, 252, 255});

        const int costY = infoY + 12;
        dessinerTextePixel(renderer_.get(), "COST", zoneShop.x + SHOP_CASE_OFFSET_X, costY, 1, SDL_Color{205, 214, 232, 255});
        if (tourSelectionnee != nullptr) {
            dessinerNombre(
                renderer_.get(),
                tourSelectionnee->cost,
                zoneShop.x + SHOP_CASE_OFFSET_X + 42,
                costY - 1,
                1,
                SDL_Color{247, 223, 95, 255});
        }
    }

    const bool upgradePossible = selectionTourValide && money_ >= coutUpgrade;
    const SDL_Color couleurUpgrade = upgradePossible ? SDL_Color{76, 170, 95, 235} : SDL_Color{88, 92, 106, 220};
    const SDL_Color couleurUpgradeContour = upgradePossible ? SDL_Color{170, 235, 182, 255} : SDL_Color{140, 145, 160, 255};
    const SDL_Color couleurUpgradeTexte = upgradePossible ? SDL_Color{228, 255, 236, 255} : SDL_Color{158, 164, 178, 255};

    dessinerRectanglePlein(renderer_.get(), boutonUpgrade.x, boutonUpgrade.y, boutonUpgrade.w, boutonUpgrade.h, couleurUpgrade);
    SDL_SetRenderDrawColor(renderer_.get(), couleurUpgradeContour.r, couleurUpgradeContour.g, couleurUpgradeContour.b, couleurUpgradeContour.a);
    SDL_RenderDrawRect(renderer_.get(), &boutonUpgrade);
    dessinerTextePixel(renderer_.get(), "UPGRADE", boutonUpgrade.x + 8, boutonUpgrade.y + 9, 1, couleurUpgradeTexte);
    if (selectionTourValide) {
        const int upgradeCoinX = boutonUpgrade.x + boutonUpgrade.w - 52;
        dessinerRectanglePlein(renderer_.get(), upgradeCoinX, boutonUpgrade.y + 10, 8, 5, SDL_Color{247, 223, 95, 255});
        dessinerRectanglePlein(renderer_.get(), upgradeCoinX + 1, boutonUpgrade.y + 11, 6, 1, SDL_Color{255, 248, 215, 255});
        dessinerNombre(renderer_.get(), coutUpgrade, upgradeCoinX + 11, boutonUpgrade.y + 7, 1, couleurUpgradeTexte);
    }
}

void Game::renderOverlayFinPartie(int largeurFenetre, int hauteurFenetre) {
    if (gameState_ == GameState::Playing) {
        return;
    }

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

void Game::renderOverlayPause(int largeurFenetre, int hauteurFenetre) {
    if (!isPaused_) {
        return;
    }

    SDL_SetRenderDrawBlendMode(renderer_.get(), SDL_BLENDMODE_BLEND);

    dessinerRectanglePlein(
        renderer_.get(),
        0,
        0,
        largeurFenetre,
        hauteurFenetre,
        SDL_Color{0, 0, 0, 140});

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
        SDL_Color{245, 245, 245, 255});
}
