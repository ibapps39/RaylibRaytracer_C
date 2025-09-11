#include "game.h"
int main()
{
    Player player =
        {
            .x = 300,
            .y = 300,
            .angle = 0,
            .dx_angle = 0,
            .dy_angle = 0,
            .pos = 0,
            .fov = 0,
            .dirx = 0,
            .dirY = 0,
            .speed = 5,
            .width = 10, //ignore for now
            .height = 10 //ignore for now
        };
    player.dx_angle = cos(player.angle) * ANGLE_SCALAR;
    player.dy_angle = sin(player.angle) * ANGLE_SCALAR;
    
    int player_tile_x, player_tile_y, player_tile_size;
    player_tile_x = (GetScreenWidth() / MAP_WIDTH) / 3;
    player_tile_y = (GetScreenHeight() / MAP_HEIGHT) / 3;
    player_tile_size = player_tile_x < player_tile_y ? player_tile_x : player_tile_y;

    int world_tile_size_x, world_tile_size_y, world_tile_size;
    world_tile_size_x   = (GetScreenWidth() / MAP_WIDTH);
    world_tile_size_y   = (GetScreenHeight() / MAP_HEIGHT);
    world_tile_size     = player_tile_x < player_tile_y ? player_tile_x : player_tile_y;
    
    init();
    display(&player, player_tile_size, world_tile_size);
    return 0;
}