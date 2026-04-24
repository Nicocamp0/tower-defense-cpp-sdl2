#pragma once

#include "Enemy.h"

class FastEnemy final : public Enemy {
public:
    FastEnemy(float vitessePixelsParSeconde, int pointsDeVie = 24, int reward = 12);

    void renderAlive(SDL_Renderer* renderer, int x, int y, int taille) const override;
};
