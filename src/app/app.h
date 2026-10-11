#pragma once

#include <SDL3/SDL.h>
#include "maze/maze.h"

class App
{
public:
    App(int cellSize, int gridSize);
    SDL_AppResult init();
    SDL_AppResult event(const SDL_Event &event);
    SDL_AppResult iterate(Maze &maze);
    // void quit();

private:
    int cellSize;
    int gridSize;
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    int transformY(int y) const;
};