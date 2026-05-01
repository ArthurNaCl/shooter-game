#include <raylib.h>

#include "entity.h"

Entity::Entity(float x, float y)
{
    this->x = x;
    this->y = y;
}

void Entity::draw()
{
    DrawTexturePro(texture, Rectangle {0, 0, size, size}, Rectangle {x, y, size, size}, Vector2 {size / 2, size / 2}, direction, color);
}