#ifndef PLAYER_H
#define PLAYER_H

#include "entity.h"

class Spit;

class Player : public Entity
{
    public:
        int lives = 5;
        bool damaged = false;
        float startTime = -1;

        Player(float x, float y);

        void update(std::vector<Spit> &spits);
};

#endif