#include "enemies/ArmoredEnemy.h"

#include <SDL2/SDL.h>
/*
ArmoredEnemy represente un ennemi blindé dans le jeu,
qui possède des caractéristiques spécifiques comme une vie augmentée et 
une résistance à certains types d'attaques.
*/

ArmoredEnemy::ArmoredEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward)
    : Enemy(vitessePixelsParSeconde, pointsDeVie, reward, false, 0.7f) {}

void ArmoredEnemy::renderAlive(SDL_Renderer* renderer, int x, int y, int taille) const {
    if (renderer == nullptr || taille <= 0) {
        return;
    }

    SDL_Rect rect{x, y, taille, taille};
    SDL_SetRenderDrawColor(renderer, 28, 122, 84, 255);//vert foncé
    SDL_RenderFillRect(renderer, &rect);
    SDL_SetRenderDrawColor(renderer, 150, 240, 205, 255); //vert clair pour les contours
    for (int i = 0; i < 3; ++i) {
        SDL_Rect couche{x + i, y + i, taille - (2 * i), taille - (2 * i)}; //couches de contours pour donner un effet de blindage
        if (couche.w > 0 && couche.h > 0) {
            SDL_RenderDrawRect(renderer, &couche);
        }
    }
}
