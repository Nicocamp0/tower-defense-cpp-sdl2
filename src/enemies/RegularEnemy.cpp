#include "enemies/RegularEnemy.h"

#include <SDL2/SDL.h>

#include <algorithm>
#include <cmath>
/*
RegularEnemy est une classe dérivée de Enemy qui représente un ennemi régulier dans le jeu.
Il a une vitesse de déplacement modérée(0.5f), des points de vie moyens(40 points de vie), et une récompense(10 pièces) à la mort décente.
La méthode renderAlive dessine l'ennemi à l'écran sous la forme d'un cercle vert avec une bordure plus claire pour le différencier des autres types d'ennemis. 
Cette apparence simple mais distincte permet de différencier facilement le RegularEnemy des autres types d'ennemis dans le jeu, tout en soulignant son rôle de base dans la hiérarchie des ennemis. 
*/
namespace {

void dessinerCerclePlein(SDL_Renderer* renderer, int centreX, int centreY, int rayon, SDL_Color couleur) {
    if (renderer == nullptr || rayon <= 0) {
        return;
    }

    SDL_SetRenderDrawColor(renderer, couleur.r, couleur.g, couleur.b, couleur.a);
    for (int y = -rayon; y <= rayon; ++y) {
        const int demiLargeur = static_cast<int>(std::sqrt(static_cast<float>((rayon * rayon) - (y * y))));
        SDL_RenderDrawLine(renderer, centreX - demiLargeur, centreY + y, centreX + demiLargeur, centreY + y);
    }
}

} // namespace

RegularEnemy::RegularEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward)
    : Enemy(vitessePixelsParSeconde, pointsDeVie, reward, false, 1.0f) {}

void RegularEnemy::renderAlive(SDL_Renderer* renderer, int x, int y, int taille) const {
    if (renderer == nullptr || taille <= 0) {
        return;
    }

    const int rayon = std::max(1, taille / 2);
    const int centreX = x + rayon;
    const int centreY = y + rayon;
    dessinerCerclePlein(renderer, centreX, centreY, rayon, SDL_Color{68, 185, 90, 255});

    SDL_SetRenderDrawColor(renderer, 180, 250, 186, 255);
    for (int r = rayon; r >= std::max(1, rayon - 1); --r) {
        const int perimetre = std::max(12, 6 * r);
        for (int i = 0; i < perimetre; ++i) {
            const float angle = (2.0f * 3.14159265f * static_cast<float>(i)) / static_cast<float>(perimetre);
            const int px = centreX + static_cast<int>(std::round(std::cos(angle) * static_cast<float>(r)));
            const int py = centreY + static_cast<int>(std::round(std::sin(angle) * static_cast<float>(r)));
            SDL_RenderDrawPoint(renderer, px, py);
        }
    }
}
