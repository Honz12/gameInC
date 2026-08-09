#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


typedef struct
{
    long unsigned int tick;
} GameData;

typedef struct
{
    int width;
    int height;
    char* chars;
    char* colors;
} SurfaceData;

SurfaceData* initSurface(int width, int height)
{
    SurfaceData* surf = malloc(sizeof(SurfaceData));
    surf->chars = malloc(width * height * sizeof(char));
    surf->colors = malloc(width * height * sizeof(char));
    return surf;
}

void printAnsiColor(int color, bool isFore)
{
    if (isFore)
    {
        printf("\x1b[%dm", (color & 0xF0) + (color >= 8 ? 90 : 30));
    }
    else
    {
        printf("\x1b[%dm", (color & 0x0F) + (color >= 8 ? 100 : 40));
    }
}

void renderGame(SurfaceData* window)
{
    char* v = window->chars;
    char* c = window->colors;
    
    for (int i = 0; i < (window->width * window->height); i++)
    {
        *v = '.';
        *c = 0xF0;
        v++;
        c++;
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
    
    while (true)
    {
        renderGame(window);
    }
}
