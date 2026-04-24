#include "enemies/StrongEnemy.h"

#include <SDL2/SDL.h>
/*
StrongEnemy est une classe dérivée de Enemy qui représente un ennemi fort dans le jeu.
Il a une vitesse de déplacement modérée(0.7f), des points de vie plus élevés(110 points de vie), et une récompense(20 pièces) à la mort plus élevée que les ennemis réguliers. 
La méthode renderAlive dessine l'ennemi à l'écran sous la forme d'un carré rouge avec une bordure plus claire pour le différencier des autres types d'ennemis. 
Cette apparence simple mais distincte permet de différencier facilement le StrongEnemy des autres types d'ennemis dans le jeu, tout en soulignant son rôle de menace plus importante dans la hiérarchie des ennemis.
*/
StrongEnemy::StrongEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward)
    : Enemy(vitessePixelsParSeconde, pointsDeVie, reward, false, 1.0f) {}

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
