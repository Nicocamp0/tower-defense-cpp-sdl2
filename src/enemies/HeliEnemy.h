#pragma once

#include "Enemy.h"

class HeliEnemy final : public Enemy {
public:
    HeliEnemy(float vitessePixelsParSeconde, int pointsDeVie = 70, int reward = 18);

    void renderAlive(SDL_Renderer* renderer, int x, int y, int taille) const override;
};
