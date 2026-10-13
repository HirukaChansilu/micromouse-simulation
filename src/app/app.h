#pragma once

#include <SDL3/SDL.h>
#include "maze/maze.h"
#include "mouse/mouse.h"

class Mouse;

class App
{
public:
    App(int cellSize, int gridSize);
    SDL_AppResult init();
    SDL_AppResult event(const SDL_Event &event);
    void iterate(Maze &maze, Mouse &mouse);
    void render();
    // void quit();

private:
    int cellSize;
    int gridSize;
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    int transformY(int y) const;
};