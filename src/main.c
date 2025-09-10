#include "game.h"
int main()
{
    init();

    Player player =
        {
            .x = 300,
            .y = 300,
            .angle = 0,
            .pos = 0,
            .fov = 0,
            .dirx = 0,
            .dirY = 0,
            .speed = 5,
            .width = 10, //ignore for now
            .height = 10 //ignore for now
        };
    
    display(&player);
    return 0;
}