#pragma once

#include "Enemy.h"

class JetEnemy final : public Enemy {
public:
    JetEnemy(float vitessePixelsParSeconde, int pointsDeVie = 45, int reward = 20);

    void renderAlive(SDL_Renderer* renderer, int x, int y, int taille) const override;
};
