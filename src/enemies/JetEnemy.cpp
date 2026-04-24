#include "JetEnemy.h"

#include <SDL2/SDL.h>
#include <algorithm>
#include <cmath>
/*
JetEnemy est une classe dérivée de Enemy qui représente un ennemi volant rapide dans le jeu.
Il a une vitesse de déplacement plus élevée(1.5f) que les autres ennemis volants, 
des points de vie plus faibles(50 points de vie), et une récompense(20 pièces) à la mort plus élevée 
que les ennemis réguliers. 
La méthode renderAlive dessine l'ennemi à l'écran sous la forme d'un triangle 
pointant vers l'avant, avec une couleur bleu clair pour le différencier des 
autres types d'ennemi.
*/

JetEnemy::JetEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward)
    : Enemy(vitessePixelsParSeconde, pointsDeVie, reward, true, 1.0f) {}

void JetEnemy::renderAlive(SDL_Renderer* renderer, int x, int y, int taille) const {
    if (renderer == nullptr || taille <= 1) {
        return;
    }

    SDL_SetRenderDrawColor(renderer, 130, 195, 255, 255);
    const SDL_Point shape[] = {
        SDL_Point{x + (taille / 2), y},
        SDL_Point{x, y + taille - 1},
        SDL_Point{x + taille - 1, y + taille - 1},
        SDL_Point{x + (taille / 2), y}};
    SDL_RenderDrawLines(renderer, shape, 4);

    for (int row = 0; row < taille; ++row) {
        const int demiLargeur = (row * 2) / 5;
        const int centreX = x + (taille / 2);
        const int yLigne = y + row;
        SDL_RenderDrawLine(renderer, centreX - demiLargeur, yLigne, centreX + demiLargeur, yLigne);
    }

    SDL_SetRenderDrawColor(renderer, 220, 241, 255, 255);
    SDL_RenderDrawLines(renderer, shape, 4);
}
