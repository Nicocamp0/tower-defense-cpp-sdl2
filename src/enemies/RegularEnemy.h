#pragma once

#include "Enemy.h"

class RegularEnemy final : public Enemy {
public:
    RegularEnemy(float vitessePixelsParSeconde, int pointsDeVie = 40, int reward = 10);

    void renderAlive(SDL_Renderer* renderer, int x, int y, int taille) const override;
};
