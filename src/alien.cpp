#include <math.h>
#include <raylib.h>
#include <vector>

#include "config.h"
#include "utils.h"

#include "alien.h"

#include "player.h"

Alien::Alien(float x, float y) : Entity(x, y)
{
    speed = .8;

    texture = LoadTexture("assets/alien.png");

    size = texture.width;
}

void Alien::update(Player player)
{
    direction = std::atan2(player.y - y, player.x - x) * 180 / PI;

    x += speed * std::cos(direction * PI / 180);
    y += speed * std::sin(direction * PI / 180);

    if (x - size / 2 < 0)
    {
        x = size / 2;
    }

    if (x + size / 2 > mapWidth)
    {
        x = mapWidth - size / 2;
    }

    if (y - size / 2 < 0)
    {
        y = size / 2;
    }

    if (y + size / 2 > mapHeight)
    {
        y = mapHeight - size / 2;
    }

    if (damaged && startTime == -1)
    {
        color = RED;

        startTime = GetTime();
    }

    if (GetTime() - startTime >= .1 && startTime != -1)
    {
        damaged = false;
        
        lives--;
    
        color = WHITE;
        
        startTime = -1;
    }
}

bool Alien::checkCollision(Entity &entity)
{
    if (CheckCollisionCircles(Vector2 {x, y}, size / 2, Vector2 {entity.x, entity.y}, entity.size / 2))
    {
        float distance = distanceBetweenPoints(Vector2 {x, y}, Vector2 {entity.x, entity.y});

        float overlap = (size / 2) + (entity.size / 2) - distance;

        x += (x - entity.x) / distance * overlap;
        y += (y - entity.y) / distance * overlap;

        entity.x -= (x - entity.x) / distance * overlap;
        entity.y -= (y - entity.y) / distance * overlap;

        return true;
    }

    return false;
}