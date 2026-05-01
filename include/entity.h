#ifndef ENTITY_H
#define ENTITY_H

class Entity
{
    public:
        float x, y;
        float size;
        float speed;
        float direction;
        Texture2D texture;
        Color color = WHITE;

        Entity(float x, float y);

        virtual void draw();
};

#endif