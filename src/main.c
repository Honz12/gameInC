#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "surfaces.c"


typedef struct
{
    long unsigned int tick;
} GameData;


void renderGame(SurfaceData* window)
{
    for (int i = 0; i < (window->width * window->height); i++)
    {
        surfaceSetChar(window, '#', i, 0);
    }
}

int main()
{
    // Init game data
    
    GameData* game_data = malloc(sizeof(GameData));
    game_data->tick = 0;

    // Init window

    SurfaceData* window = initSurface(40, 20);

    // Game code ...
    
    if (true)
    {
        renderGame(window);
        surfaceDump(window);
    }

    // Free all allocated memory

    freeSurface(window);
    free(game_data);
}
