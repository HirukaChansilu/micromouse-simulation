#include <cstdio>
#include <cstring>
#include "app.h"
#include "mouse/mouse.h"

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

void App::iterate(Maze &maze, Mouse &mouse)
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
            // FOR THE KNOWN MAZE
            SDL_SetRenderDrawColor(renderer, 102, 0, 0, SDL_ALPHA_OPAQUE); /* white, low alpha */

            Cell &cell = maze.getCell(x, y);
            unsigned int walls = cell.getWalls();

            Cell &cellMouse = mouse.getMaze().getCell(x, y);
            unsigned int wallsMouse = cellMouse.getWalls();

            // FILL BASED ON MOUSE'S INTERNAL MAZE REPRESENTATION
            SDL_SetRenderDrawColor(renderer, 0, 0, (int)(255*(mouse.getLongestDistance() - cellMouse.getValue()) / mouse.getLongestDistance()), SDL_ALPHA_OPAQUE); /* white, low alpha */

            SDL_FRect cellRect;
            cellRect.w = cellSize;
            cellRect.h = cellSize;
            cellRect.x = x * cellSize;
            cellRect.y = transformY((y + 1) * cellSize);

            SDL_RenderFillRect(renderer, &cellRect);

            // ORIGINAL MAZE RENDERING
            SDL_SetRenderDrawColor(renderer, 102, 0, 0, SDL_ALPHA_OPAQUE); /* white, low alpha */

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

            float textX = ((2 * x + 1) * cellSize - textWidth) / 2.0f;
            float textY = ((2 * y + 1) * cellSize + textHeight) / 2.0f - 12.0f;

            SDL_RenderDebugText(renderer, textX, transformY(textY), text);

            // FOR THE MAZE FROM MOUSE'S PERSPECTIVE

            SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE); /* white, low alpha */

            if (wallsMouse & 0b0001) // North wall
            {
                SDL_RenderLine(renderer, x * cellSize, transformY((y + 1) * cellSize), (x + 1) * cellSize, transformY((y + 1) * cellSize));
            }
            if (wallsMouse & 0b0010) // East wall
            {
                SDL_RenderLine(renderer, (x + 1) * cellSize, transformY(y * cellSize), (x + 1) * cellSize, transformY((y + 1) * cellSize));
            }
            if (wallsMouse & 0b0100) // South wall
            {
                SDL_RenderLine(renderer, x * cellSize, transformY(y * cellSize), (x + 1) * cellSize, transformY(y * cellSize));
            }
            if (wallsMouse & 0b1000) // West wall
            {
                SDL_RenderLine(renderer, x * cellSize, transformY(y * cellSize), x * cellSize, transformY((y + 1) * cellSize));
            }

            int value = mouse.getMaze().getCell(x, y).getValue();

            char valueText[64];

            std::snprintf(
                valueText,
                sizeof(valueText),
                "%d",
                value);

            float valueTextWidth = static_cast<float>(std::strlen(valueText) * 8);
            float valueTextHeight = 8.0f;

            float valueTextX = ((2 * x + 1) * cellSize - valueTextWidth) / 2.0f;
            float valueTextY = ((2 * y + 1) * cellSize - valueTextHeight) / 2.0f + 12.0f;

            SDL_SetRenderDrawColor(renderer, 0, 153, 153, SDL_ALPHA_OPAQUE); /* white, low alpha */

            SDL_RenderDebugText(renderer, valueTextX, transformY(valueTextY), valueText);
        }
    }

    // Render the mouse
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, SDL_ALPHA_OPAQUE); /* green, full alpha */

    rect.x = mouse.getX() * cellSize + cellSize / 4.0f;
    rect.y = transformY((mouse.getY() + 1) * cellSize) + cellSize / 4.0f;
    rect.w = cellSize / 2.0f;
    rect.h = cellSize / 2.0f;

    SDL_RenderFillRect(renderer, &rect);

    char mouseDirection[64];

    std::snprintf(
        mouseDirection,
        sizeof(mouseDirection),
        mouse.getDirection() == 1 << 0 ? "North" : mouse.getDirection() == 1 << 1 ? "East"
                                               : mouse.getDirection() == 1 << 2   ? "South"
                                                                                  : "West");

    float directionWidth = static_cast<float>(std::strlen(mouseDirection) * 8);
    float directionHeight = 8.0f;

    float directionX = ((2 * mouse.getX() + 1) * cellSize - directionWidth) / 2.0f;
    float directionY = ((2 * mouse.getY() + 1) * cellSize + directionHeight) / 2.0f;

    SDL_RenderDebugText(renderer, directionX, transformY(directionY), mouseDirection);

    SDL_SetRenderDrawColor(renderer, 255, 0, 0, SDL_ALPHA_OPAQUE); /* white, low alpha */

    SDL_RenderDebugText(renderer, directionX, transformY(directionY), mouseDirection);
}

void App::render()
{
    SDL_RenderPresent(renderer); /* show the canvas we've been drawing on. */
}