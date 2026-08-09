#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include "surfaces.c"


typedef struct
{
    unsigned int tick;
} GameData;


void renderGame(SurfaceData* window, GameData* game_data)
{
    for (int i = 0; i < (window->width * window->height); i++)
    {
        surfaceSetChar(window, ((i + game_data->tick) % 11 == 0) ? '#' : ' ', i, 0);
    }
}

int main()
{
    // Init game data
    
    GameData* game_data = malloc(sizeof(GameData));
    game_data->tick = 0;

    // Init window

    SurfaceData* window = initSurface(60, 30);

    // Game code ...
    
    while (true)
    {
        renderGame(window, game_data);
        printf("\x1b[H");
        surfaceDump(window);
        printf("TICK: %d\n", game_data->tick);
        game_data->tick++;
        usleep(10000);
    }

    // Free all allocated memory

    freeSurface(window);
    free(game_data);
}
