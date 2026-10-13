#define SDL_MAIN_USE_CALLBACKS 1 /* use the callbacks instead of main() */
#define GRID_SIZE 16
#define CELL_SIZE 72

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <vector>
#include <utility>
#include "app/app.h"
#include "maze/maze.h"
#include "mouse/mouse.h"
#include <thread>
#include <chrono>

std::vector<std::pair<int, int>> endPoints = {
    {7, 7},
    {7, 8},
    {8, 7},
    {8, 8}}; /* Define the end point(s) for the mouse */

Maze maze = Maze(GRID_SIZE);
Mouse mouse = Mouse(0, 0, 0b0001, GRID_SIZE, endPoints); /* Initialize the mouse at (0, 0) facing North */

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    App *app = new App(CELL_SIZE, GRID_SIZE);

    SDL_AppResult result = app->init();
    if (result == SDL_APP_FAILURE)
    {
        delete app;
    }
    *appstate = app;

    maze.loadMaze("src/maze.txt");
    mouse.getMaze().loadMaze("src/mouse_data.txt"); /* Initialize the mouse's internal maze representation */
    mouse.floodFill(app); /* Perform flood fill to calculate distances from the end point(s) */

    return result;
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    App *app = static_cast<App *>(appstate);
    return app->event(*event);
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate)
{
    App *app = static_cast<App *>(appstate);

    // MOUSE LOGIC HERE
    mouse.addWallAtCurrentPosition(maze); /* Add walls to the mouse's internal maze representation based on its current position */
    mouse.move(); /* Move the mouse based on its current direction and the walls in its internal maze representation */

    // RENDERING LOGIC HERE
    app->iterate(maze, mouse);
    // mouse.floodFill(app); /* Perform flood fill to recalculate distances from the end point(s) after the mouse has moved */
    app->render();

    std::this_thread::sleep_for(std::chrono::milliseconds(50)); /* Slow down the simulation for better visualization */

    return SDL_APP_CONTINUE; /* carry on with the program! */
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    /* SDL will clean up the window/renderer for us. */
}