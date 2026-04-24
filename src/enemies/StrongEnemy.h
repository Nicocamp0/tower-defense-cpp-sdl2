#pragma once

#include "Enemy.h"

class StrongEnemy final : public Enemy {
public:
    StrongEnemy(float vitessePixelsParSeconde, int pointsDeVie = 110, int reward = 20);

    void renderAlive(SDL_Renderer* renderer, int x, int y, int taille) const override;
};
