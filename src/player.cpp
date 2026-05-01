#include <math.h>
#include <raylib.h>
#include <vector>

#include "config.h"

#include "player.h"

#include "spit.h"

Player::Player(float x, float y) : Entity(x, y)
{
    speed = 1;
    direction = -90;

    texture = LoadTexture("assets/player.png");
    size = texture.width;
}

void Player::update(std::vector<Spit> &spits)
{
    if (IsKeyDown(KEY_A))
    {
        direction -= 5;
    }

    if (IsKeyDown(KEY_D))
    {
        direction += 5;
    }

    if (IsKeyDown(KEY_W))
    {
        x += speed * std::cos(direction * PI / 180);
        y += speed * std::sin(direction * PI / 180);
    }

    if (IsKeyDown(KEY_S))
    {
        x -= speed * .8 * std::cos(direction * PI / 180);
        y -= speed * .8 * std::sin(direction * PI / 180);
    }

    if (IsKeyPressed(KEY_SPACE))
    {
        spits.push_back(Spit(x + size / 2 * std::cos(direction * PI / 180), y + size / 2 * std::sin(direction * PI / 180), direction));
    }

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
        lives--;

        color = GRAY;

        startTime = GetTime();
    }

    if (GetTime() - startTime >= 3 && startTime != -1)
    {
        damaged = false;
    
        color = WHITE;
        
        startTime = -1;
    }
}