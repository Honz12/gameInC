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
    // Allocate space for characters + newlines per row + null terminator
    int totalDumpSize = surf->charBufferSize + surf->height + 1;
    char* surfaceDumpString = malloc(totalDumpSize * sizeof(char));

    int writeIdx = 0;

    for (int y = 0; y < surf->height; y++)
    {
        for (int x = 0; x < surf->width; x++)
        {
            int readIdx = x + y * surf->width;
            surfaceDumpString[writeIdx++] = surf->chars[readIdx];
        }
        surfaceDumpString[writeIdx++] = '\n'; // Add newline at the end of every row
    }
    
    surfaceDumpString[writeIdx] = '\0'; // Null-terminate string

    printf("%s", surfaceDumpString);

    free(surfaceDumpString);
}
