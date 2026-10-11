#include <cstdio>
#include <cstring>
#include "app.h"

App::App(int cellSize, int gridSize)
    : cellSize(cellSize), gridSize(gridSize)
{
}

int App::transformY(int y) const
{
    return (gridSize * cellSize) - y;
}

SDL_AppResult App::init()
{
    int i;

    SDL_SetAppMetadata("Micro Mouse Simulation", "1.0", "com.hirukachansilu.micromousesimulator");

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("micromousesimulator", cellSize * gridSize + 1, cellSize * gridSize + 1, SDL_WINDOW_RESIZABLE | SDL_WINDOW_BORDERLESS, &window, &renderer))
    {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderLogicalPresentation(renderer, cellSize * gridSize + 1, cellSize * gridSize + 1, SDL_LOGICAL_PRESENTATION_LETTERBOX);

    return SDL_APP_CONTINUE; /* carry on with the program! */
}

SDL_AppResult App::event(const SDL_Event &event)
{
    if (event.type == SDL_EVENT_QUIT)
    {
        return SDL_APP_SUCCESS; /* end the program, reporting success to the OS. */
    }
    return SDL_APP_CONTINUE; /* carry on with the program! */
}

SDL_AppResult App::iterate(Maze &maze)
{
    SDL_FRect rect;

    SDL_SetRenderDrawColor(renderer, 33, 33, 33, SDL_ALPHA_OPAQUE); /* dark gray, full alpha */
    SDL_RenderClear(renderer);                                      /* start with a blank canvas. */

    // Render the Grid
    SDL_SetRenderDrawColor(renderer, 26, 26, 26, SDL_ALPHA_OPAQUE); /* white, low alpha */
    for (int i = 0; i <= gridSize; ++i)
    {
        // Draw vertical lines
        SDL_RenderLine(renderer, i * cellSize, 0, i * cellSize, gridSize * cellSize);
        // Draw horizontal lines
        SDL_RenderLine(renderer, 0, i * cellSize, gridSize * cellSize, i * cellSize);
    }

    // Render the maze cells

    const int size = maze.getSize();

    for (int y = 0; y < size; ++y)
    {
        for (int x = 0; x < size; ++x)
        {
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE); /* white, low alpha */

            Cell &cell = maze.getCells()[y][x];
            unsigned int walls = cell.getWalls();

            if (walls & 0b0001) // North wall
            {
                SDL_RenderLine(renderer, x * cellSize, transformY((y + 1) * cellSize), (x + 1) * cellSize, transformY((y + 1) * cellSize));
            }
            if (walls & 0b0010) // East wall
            {
                SDL_RenderLine(renderer, (x + 1) * cellSize, transformY(y * cellSize), (x + 1) * cellSize, transformY((y + 1) * cellSize));
            }
            if (walls & 0b0100) // South wall
            {
                SDL_RenderLine(renderer, x * cellSize, transformY(y * cellSize), (x + 1) * cellSize, transformY(y * cellSize));
            }
            if (walls & 0b1000) // West wall
            {
                SDL_RenderLine(renderer, x * cellSize, transformY(y * cellSize), x * cellSize, transformY((y + 1) * cellSize));
            }

            SDL_SetRenderDrawColor(renderer, 52, 52, 52, SDL_ALPHA_OPAQUE); /* white, low alpha */

            char text[64];

            std::snprintf(
                text,
                sizeof(text),
                "(%d,%d)",
                x,
                y);

            float textWidth = static_cast<float>(std::strlen(text) * 8);
            float textHeight = 8.0f;

            // 2. Compute the centered x and y coordinates
            float textX = ((2 * x + 1) * cellSize - textWidth) / 2.0f;
            float textY = ((2 * y + 1) * cellSize + textHeight) / 2.0f;

            // 3. Draw the text (uses the current SDL_SetRenderDrawColor)
            SDL_RenderDebugText(renderer, textX, transformY(textY), text);
        }
    }

    /* draw a filled rectangle in the middle of the canvas. */
    // SDL_SetRenderDrawColor(renderer, 0, 0, 255, SDL_ALPHA_OPAQUE); /* blue, full alpha */
    // rect.x = rect.y = 100;
    // rect.w = 440;
    // rect.h = 280;
    // SDL_RenderFillRect(renderer, &rect);

    // /* draw a unfilled rectangle in-set a little bit. */
    // SDL_SetRenderDrawColor(renderer, 0, 255, 0, SDL_ALPHA_OPAQUE); /* green, full alpha */
    // rect.x += 30;
    // rect.y += 30;
    // rect.w -= 60;
    // rect.h -= 60;
    // SDL_RenderRect(renderer, &rect);

    // /* draw two lines in an X across the whole canvas. */
    // SDL_SetRenderDrawColor(renderer, 255, 255, 0, SDL_ALPHA_OPAQUE); /* yellow, full alpha */
    // SDL_RenderLine(renderer, 0, 0, 640, 480);
    // SDL_RenderLine(renderer, 0, 480, 640, 0);

    SDL_RenderPresent(renderer); /* put it all on the screen! */

    return SDL_APP_CONTINUE; /* carry on with the program! */
}