#include <stdio.h>
#include <math.h>
#include <time.h>
#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include "raylib.h"

#define MAP_WIDTH 17
#define MAP_HEIGHT 10
#define MAP_AREA MAP_WIDTH *MAP_HEIGHT
#define PLAYER_SIZE 1

uint8_t MAP[MAP_WIDTH * MAP_HEIGHT] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1,
    1, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1,
    1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
    1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 1,
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

int get_tile(int x, int y)
{
    return x + MAP_WIDTH * y;
}
void set_tile(int x, int y, uint8_t value)
{
    MAP[get_tile(x, y)] = value;
}

struct Player
{
    float x, y;
    float angle;
    float pos;
    float fov;
    float dirx, dirY;
    float speed;
    int width, height;
} typedef Player;

// struct INIT_LIST
// {
//     Player* player;

// } typedef initializer_list;

void player_move(Player *player)
{
    if (IsKeyDown(KEY_W))
    {
        player->y -= player->speed;
    }
    if (IsKeyDown(KEY_A))
    {
        player->x -= player->speed;
    }
    if (IsKeyDown(KEY_S))
    {
        player->y += player->speed;
    }
    if (IsKeyDown(KEY_D))
    {
        player->x += player->speed;
    }
}

void init()
{
    InitWindow(1000, 500, "GAME");
    SetTargetFPS(60);
}
void drawPlayer(Player *player)
{
    int tx, ty, tile_size;
    tx = (GetScreenWidth() / MAP_WIDTH) / 3;
    ty = (GetScreenHeight() / MAP_HEIGHT) / 3;
    tile_size = tx < ty ? tx : ty;
    DrawRectangle(player->x, player->y, tx, ty, MAGENTA);
}
void drawMap(int map[MAP_AREA])
{
    int x_offset, y_offset, tx, ty, tile_size;
    tx = GetScreenWidth() / MAP_WIDTH;
    ty = GetScreenHeight() / MAP_HEIGHT;
    tile_size = tx < ty ? tx : ty;
    x_offset = 0;
    y_offset = 0;

    for (size_t row = 0; row < MAP_HEIGHT; row++)
    {
        for (size_t col = 0; col < MAP_WIDTH; col++)
        {
            Color wall_color = MAP[get_tile(col, row)] == 1 ? BLACK : WHITE;
            DrawRectangle(
                x_offset + col * tile_size,
                y_offset + row * tile_size,
                tile_size-1,
                tile_size-1,
                wall_color);
        }
    }
}
void display(Player *player)
{
    while (!WindowShouldClose())
    {
        player_move(player);
        BeginDrawing();
        ClearBackground(GRAY);
        drawMap(MAP);
        drawPlayer(player);
        EndDrawing();
    }
    CloseWindow();
}

// void raycast()
// {

//     // Calculate ray direction based on current column (x)
//     // x-coordinate in camera space
//     // Define starting position of the ray
//     // Step size for moving the ray
//     // Grid map coordinates
//     // Distance to the wall
//     // Flag for wall hit
//     // Move ray one step forward
//     // Small steps for better precision
//     // Check if the ray has hit a wall
//     // Ray went out of bounds
//     // Indicate no hit, or max distance
//     // Correct the "fisheye" effect
//     // Calculate wall height based on distance
//     // Calculate y-coordinates for drawing
//     // Draw the vertical line for the wall

//     for (size_t row = 0; row < MAP_HEIGHT; row++)
//     {
//         for (size_t col = 0; col < MAP_WIDTH; col++)
//         {
//             if (MAP[get_tile(col, row)] == 1)
//             {
//                 DrawRectangle();
//             }
//             else
//             {
//                 DrawRectangle();
//             }
//         }
//     }
// }