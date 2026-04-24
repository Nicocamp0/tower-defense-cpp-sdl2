#include "ArmoredEnemy.h"

#include <SDL2/SDL.h>

ArmoredEnemy::ArmoredEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward)
    : Enemy(vitessePixelsParSeconde, pointsDeVie, reward, false, 0.6f) {}

void ArmoredEnemy::renderAlive(SDL_Renderer* renderer, int x, int y, int taille) const {
    if (renderer == nullptr || taille <= 0) {
        return;
    }

    SDL_Rect rect{x, y, taille, taille};
    SDL_SetRenderDrawColor(renderer, 28, 122, 84, 255);
    SDL_RenderFillRect(renderer, &rect);
    SDL_SetRenderDrawColor(renderer, 150, 240, 205, 255);
    for (int i = 0; i < 3; ++i) {
        SDL_Rect couche{x + i, y + i, taille - (2 * i), taille - (2 * i)};
        if (couche.w > 0 && couche.h > 0) {
            SDL_RenderDrawRect(renderer, &couche);
        }
    }
}
