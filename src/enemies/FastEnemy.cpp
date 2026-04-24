#include "enemies/FastEnemy.h"

#include <SDL2/SDL.h>
/*
FastEnemy est une classe dérivée de Enemy qui représente un ennemi rapide dans le jeu.
Il a une vitesse de déplacement plus élevée(1.0f) que les ennemis réguliers, 
mais des points de vie plus faibles(30 points de vie). Une récompense(15 pièces) à la mort plus élevée que les ennemis réguliers.
La méthode renderAlive dessine l'ennemi à l'écran sous la forme d'un triangle pointant 
vers l'avant, avec une couleur jaune vif pour le différencier des autres types d'ennemis.


*/
FastEnemy::FastEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward)
    : Enemy(vitessePixelsParSeconde, pointsDeVie, reward, false, 1.0f) {}

void FastEnemy::renderAlive(SDL_Renderer* renderer, int x, int y, int taille) const {
    if (renderer == nullptr || taille <= 1) {
        return;
    }

    SDL_SetRenderDrawColor(renderer, 243, 204, 42, 255);// Jaune vif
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
