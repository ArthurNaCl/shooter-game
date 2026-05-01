#include <math.h>
#include <raylib.h>

#include "config.h"

#include "spit.h"

Spit::Spit(float x, float y, float direction) : Entity(x, y)
{
    this->direction = direction;

    speed = 3;

    texture = LoadTexture("assets/spit.png");
    size = texture.width;
}

void Spit::draw()
{
    DrawTexturePro(texture, Rectangle {0, 0, 8, 8}, Rectangle {x, y, size, size}, Vector2 {size / 2, size / 2}, 0, color);
}

void Spit::update()
{
    x += speed * std::cos(direction * PI / 180);
    y += speed * std::sin(direction * PI / 180);
}

bool Spit::checkCollision(Entity entity)
{
    return CheckCollisionCircles(Vector2 {x, y}, size / 2, Vector2 {entity.x, entity.y}, entity.size / 2);
}

bool Spit::outOfMap()
{
    return x - size / 2 < 0 || x + size / 2 > mapWidth || y - size / 2 < 0 || y + size / 2 > mapWidth;
}