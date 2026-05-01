#include <raylib.h>
#include <vector>

#include "config.h"

#include "alien.h"
#include "player.h"
#include "spit.h"

int main()
{
    InitWindow(screenWidth, screenHeight, "Shooter");

    SetTargetFPS(60);

    Texture2D backgroundTexture = LoadTexture("assets/background.png");

    Camera2D camera;
    camera.offset = {screenWidth / 2, screenHeight / 2};
    camera.rotation = 0;
    camera.zoom = 4;

    Player player = Player(mapWidth / 2, mapHeight / 2);

    std::vector<Spit> spits;

    std::vector<Alien> alienWave;

    bool game = true;

    int wave = 0;

    while (!WindowShouldClose())
    {
        if (game)
        {
            // Fullscreen

            if (IsKeyPressed(KEY_F) || IsKeyPressed(KEY_F11))
            {
                ToggleFullscreen();
            }

            // New Alien Wave

            if (alienWave.size() == 0)
            {
                wave++;

                for (int i = 0; i < wave; i++)
                {
                    float randomX, randomY;

                    do
                    {
                        randomX = GetRandomValue(0, mapWidth + 1);
                    }
                    while(randomX < player.x - 500 || (randomX > player.x - 200 && randomX < player.x + 200) || randomX > player.x + 500);

                    do
                    {
                        randomY = GetRandomValue(0, mapHeight + 1);
                    }
                    while(randomY < player.y - 500 || (randomY > player.y - 200 && randomY < player.y + 200) || randomY > player.y + 500);

                    alienWave.push_back(Alien(randomX, randomY));
                }
            }

            // Alien Wave Update

            for (int i = 0; i < alienWave.size(); i++)
            {
                alienWave[i].update(player);

                for (int j = 0; j < alienWave.size(); j++)
                {
                    if (i != j)
                    {
                        alienWave[i].checkCollision(alienWave[j]);
                    }

                    if (alienWave[i].checkCollision(player))
                    {
                        player.damaged = true;
                    }
                }

                if (alienWave[i].lives == 0)
                {
                    alienWave.erase(alienWave.begin() + i);
                }
            }

            // Player Update

            player.update(spits);

            if (player.lives == 0)
            {
                game = false;
            }

            // Spits Update

            for (int i = spits.size() - 1; i >= 0; i--)
            {
                spits[i].update();

                bool erased = false;

                for (int j = alienWave.size() - 1; j >= 0; j--)
                {
                    if (spits[i].checkCollision(alienWave[j]))
                    {
                        spits.erase(spits.begin() + i);
                        alienWave[j].damaged = true;

                        erased = true;

                        break;
                    }
                }

                if (erased)
                {
                    continue;
                }

                if (spits[i].outOfMap())
                {
                    spits.erase(spits.begin() + i);
                }
            }

            camera.target = Vector2 {player.x, player.y};

            BeginDrawing();

                BeginMode2D(camera);

                    for (int i = 0; i < mapHeight; i += backgroundTexture.width)
                    {
                        for (int j = 0; j < mapWidth; j += backgroundTexture.height)
                        {
                            DrawTexturePro(backgroundTexture, Rectangle {0, 0, (float) backgroundTexture.width, (float) backgroundTexture.height}, Rectangle {(float) j, (float) i, (float) backgroundTexture.width, (float) backgroundTexture.height}, Vector2 {0, 0}, 0, WHITE);
                        }
                    }

                    DrawRectangleLines(0, 0, mapWidth, mapHeight, WHITE);

                    for (int i = 0; i < alienWave.size(); i++)
                    {
                        alienWave[i].draw();
                    }

                    player.draw();

                    for (int i = 0; i < spits.size(); i++)
                    {
                        spits[i].draw();
                    }

                EndMode2D();

                // GUI

                DrawText(TextFormat("Wave %i", wave), 25, 25, 50, WHITE);
                DrawText(TextFormat("Lives: %i", player.lives), 25, 100, 50, WHITE);

            EndDrawing();
        }
        else
        {
            BeginDrawing();

                ClearBackground(BLACK);

                DrawText("Game Over", 25, 25, 50, WHITE);

            EndDrawing();
        }
    }
    
    CloseWindow();

    return 0;
}
