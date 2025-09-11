#include <stdio.h>
#include <math.h>
#include <time.h>
#include <assert.h>
#include <stdint.h>
#include <stdlib.h>

#include "raylib.h"
#include "rlgl.h"

#define MAP_WIDTH 17
#define MAP_HEIGHT 10
#define MAP_AREA MAP_WIDTH *MAP_HEIGHT
#define PLAYER_SIZE 1
#define ANGLE_SCALAR 5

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
    float angle, dx_angle, dy_angle;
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
    if (IsKeyDown(KEY_A))
    {
        player->angle -= 0.1f;

        if (player->angle < 0) 
        {
            player->angle += 2 * PI;
        }
        player->x -= player->speed;
    }
    if (IsKeyDown(KEY_D))
    {
        player->angle += 0.1f;
        if (player->angle > 2 * PI) 
        {
            player->angle -= 2 * PI;
        }
        player->x += player->speed;
    }

    player->dx_angle = cosf(player->angle);
    player->dy_angle = sinf(player->angle);

    if (IsKeyDown(KEY_W))
    {
        player->y -= player->speed;
    }
    if (IsKeyDown(KEY_S))
    {
        player->y += player->speed;
    }
}

void init()
{
    InitWindow(1000, 500, "GAME");
    SetTargetFPS(60);
}
void drawPlayer(Player *player, int tile_size)
{
    DrawRectangle(player->x, player->y, tile_size, tile_size, MAGENTA);
}
void drawRayLine(Player *player)
{    
    Vector2 pv = {
        player->x, 
        player->y
    };
    Vector2 pv2 = 
    {
        player->x + player->dx_angle * ANGLE_SCALAR*10,
        player->y + player->dy_angle * ANGLE_SCALAR*10
    };
    DrawLineEx(pv, pv2, 5, RED);
}
void drawMap(int map[MAP_AREA], int world_tile_size)
{
    int x_offset, y_offset;
    x_offset = 0;
    y_offset = 0;

    for (size_t row = 0; row < MAP_HEIGHT; row++)
    {
        for (size_t col = 0; col < MAP_WIDTH; col++)
        {
            Color wall_color = MAP[get_tile(col, row)] == 1 ? BLACK : WHITE;
            DrawRectangle(
                x_offset + col * world_tile_size,
                y_offset + row * world_tile_size,
                world_tile_size - 1,
                world_tile_size - 1,
                wall_color);
        }
    }
}
void display(Player *player, int player_tile_size, int world_tile_size)
{
    while (!WindowShouldClose())
    {
        player_move(player);
        BeginDrawing();
        ClearBackground(GRAY);
        drawMap(MAP, world_tile_size);
        drawPlayer(player, player_tile_size);
        drawRayLine(player);
        EndDrawing();
    }
    CloseWindow();
}