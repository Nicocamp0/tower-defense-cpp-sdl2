#include "HeliEnemy.h"

#include <SDL2/SDL.h>

#include <algorithm>
#include <cmath>

/*
HeliEnemy est une classe dérivée de Enemy qui représente un ennemi volant dans le jeu.
Il a une vitesse de déplacement modérée(0.7f), des points de vie moyens(70 points de vie), 
et une récompense(15 pièces)à la mort décente.
La méthode renderAlive dessine l'ennemi à l'écran sous la forme d'un cercle bleu clair avec une ligne horizontale pour représenter les pales de l'hélicoptère, et une petite cabine au centre du cercle. 
Cette apparence distincte permet de différencier facilement le HeliEnemy des autres types d'ennemis dans le jeu, et souligne son statut d'ennemi volant qui peut traverser les obstacles.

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

HeliEnemy::HeliEnemy(float vitessePixelsParSeconde, int pointsDeVie, int reward)
    : Enemy(vitessePixelsParSeconde, pointsDeVie, reward, true, 1.0f) {}

void HeliEnemy::renderAlive(SDL_Renderer* renderer, int x, int y, int taille) const {
    if (renderer == nullptr || taille <= 2) {
        return;
    }

    const int rayon = std::max(1, taille / 2);
    const int centreX = x + rayon;
    const int centreY = y + rayon;
    dessinerCerclePlein(renderer, centreX, centreY, rayon, SDL_Color{74, 160, 245, 255});

    SDL_SetRenderDrawColor(renderer, 210, 238, 255, 255);
    SDL_RenderDrawLine(renderer, x - 1, y + (taille / 3), x + taille, y + (taille / 3));

    SDL_Rect cabine{centreX - 2, centreY - 2, 4, 4};
    SDL_RenderFillRect(renderer, &cabine);
}
