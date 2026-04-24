#pragma once

#include "Enemy.h"

class ArmoredEnemy final : public Enemy {
public:
    ArmoredEnemy(float vitessePixelsParSeconde, int pointsDeVie = 95, int reward = 22);

    void renderAlive(SDL_Renderer* renderer, int x, int y, int taille) const override;
};
