#ifndef ALIEN_H
#define ALIEN_H

#include "entity.h"

class Player;

class Alien : public Entity
{
    public:
        int lives = 3;
        bool damaged = false;
        float startTime = -1;

        Alien(float x, float y);

        void update(Player player);

        bool checkCollision(Entity &entity);
};

#endif