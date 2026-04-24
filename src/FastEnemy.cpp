#include "FastEnemy.h"

#include <SDL2/SDL.h>

FastEnemy::FastEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward)
    : Enemy(vitessePixelsParSeconde, pointsDeVie, reward, false, 1.0f) {}

void FastEnemy::renderAlive(SDL_Renderer* renderer, int x, int y, int taille) const {
    if (renderer == nullptr || taille <= 1) {
        return;
    }

    SDL_SetRenderDrawColor(renderer, 243, 204, 42, 255);
    const SDL_Point triangle[] = {
        SDL_Point{x + (taille / 2), y},
        SDL_Point{x, y + taille - 1},
        SDL_Point{x + taille - 1, y + taille - 1},
        SDL_Point{x + (taille / 2), y}};
    SDL_RenderDrawLines(renderer, triangle, 4);

    //remplissage simple ligne par ligne.
    for (int row = 0; row < taille; ++row) {
        const int demiLargeur = row / 2;
        const int centreX = x + (taille / 2);
        const int yLigne = y + row;
        SDL_RenderDrawLine(renderer, centreX - demiLargeur, yLigne, centreX + demiLargeur, yLigne);
    }

    SDL_SetRenderDrawColor(renderer, 255, 245, 170, 255);
    SDL_RenderDrawLines(renderer, triangle, 4);
}
