#include "StrongEnemy.h"

#include <SDL2/SDL.h>

StrongEnemy::StrongEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward)
    : Enemy(vitessePixelsParSeconde, pointsDeVie, reward, false, 0.9f) {}

void StrongEnemy::renderAlive(SDL_Renderer* renderer, int x, int y, int taille) const {
    if (renderer == nullptr || taille <= 0) {
        return;
    }

    SDL_Rect rect{x, y, taille, taille};
    SDL_SetRenderDrawColor(renderer, 225, 74, 63, 255);
    SDL_RenderFillRect(renderer, &rect);

    SDL_SetRenderDrawColor(renderer, 255, 208, 208, 255);
    SDL_RenderDrawRect(renderer, &rect);
}
