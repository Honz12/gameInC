#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


typedef struct
{
    int width;
    int height;
    int charBufferSize;
    char* chars;
} SurfaceData;


SurfaceData* initSurface(int width, int height)
{
    SurfaceData* surf = malloc(sizeof(SurfaceData));
    surf->width = width;
    surf->height = height;
    surf->charBufferSize = width * height;
    surf->chars = malloc(surf->charBufferSize * sizeof(char));
    return surf;
}


void freeSurface(SurfaceData* surf)
{
    free(surf->chars);
    free(surf);
}

void surfaceSetChar(SurfaceData* surf, char c, int x, int y)
{
    int addr = x + y * surf->width;
    
    if (0 <= addr && addr < surf->charBufferSize)
    {
        surf->chars[addr] = c;
    }
}

void surfaceDump(SurfaceData* surf)
{
    char* surfaceDumpString = malloc((surf->charBufferSize + surf->height + 1) * sizeof(char));

    for (int i = 0; i <= surf->charBufferSize; i++)
    {
        if (i == surf->charBufferSize)
        {
            surfaceDumpString[i] = '\0'; // null terminator
        }
        else if (i != 0 && i % surf->width == 0)
        {
            surfaceDumpString[i] = '\n';
        }
        else
        {
            surfaceDumpString[i] = surf->chars[i];
        }
    }
    
    printf("%s", surfaceDumpString);

    free(surfaceDumpString);
}
