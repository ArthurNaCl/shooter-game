#ifndef SPIT_H
#define SPIT_H

#include "entity.h"

class Spit : public Entity
{
    public:
        Spit(float x, float y, float direction);

        void draw() override;

        void update();

        bool checkCollision(Entity entity);

        bool outOfMap();
};

#endif