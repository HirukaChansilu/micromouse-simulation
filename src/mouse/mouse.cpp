#include "mouse.h"
#include "app/app.h"
#include "cell/cell.h"
#include <vector>
#include <iostream>
#include <fstream>

Mouse::Mouse(int x, int y, int direction, int mazeSize, std::vector<std::pair<int, int>> endPoints)
    : x(x), y(y), direction(direction), maze(mazeSize), isFinished(false), longestDistance(0)
{
    // Initialize the mouse with the given end points
    for (const auto &point : endPoints)
    {
        int endX = point.first;
        int endY = point.second;

        maze.getCell(endX, endY).setValue(0);
        maze.getCell(endX, endY).setIsEndpoint(true);
        // fillQueue.push({endX, endY});
    }
}

int Mouse::getX() const
{
    return x;
}

int Mouse::getY() const
{
    return y;
}

int Mouse::getDirection() const
{
    return direction;
}

void Mouse::setX(int x)
{
    this->x = x;
}

void Mouse::setY(int y)
{
    this->y = y;
}

void Mouse::setDirection(int direction)
{
    this->direction = direction;
}

Maze &Mouse::getMaze()
{
    return maze;
}

void Mouse::addWallAtCurrentPosition(Maze &mainMaze)
{
    int wallBitmask = mainMaze.getCell(x, y).getWalls();
    maze.addWall(x, y, wallBitmask);
}

void Mouse::move()
{
    if (isFinished)
        return; // If the mouse has reached an endpoint, do not move further

    if (maze.getCell(x, y).getIsEndpoint())
    {
        isFinished = true;
        maze.saveMaze("src/mouse_data.txt"); // Save the maze to a file when the mouse reaches an endpoint
        return;
    }

    std::vector<std::pair<Cell *, int>> neighbors = maze.getNeighbors({x, y});

    if (neighbors.empty())
    {
        std::cerr << "Mouse is stuck! No valid moves available." << std::endl;
        return;
    }

    std::vector<std::pair<Cell *, int>> validMoves;
    bool forwardMoveAvailable = false;

    for (std::pair<Cell *, int> neighbor : neighbors)
    {
        Cell &currentNeighbor = *neighbor.first;

        if (currentNeighbor.getValue() < maze.getCell(x, y).getValue())
        {
            validMoves.push_back(neighbor);
            if (neighbor.second == direction)
            {
                forwardMoveAvailable = true;
            }
        }
    }

    if (validMoves.empty())
    {
        std::cerr << "Recalculating..." << std::endl;
        fillQueue.push({x, y});
        floodFill(nullptr); // Pass nullptr since we don't need to render during recalculation
        return;
    }

    if (forwardMoveAvailable)
    {
        // Move forward
        switch (direction)
        {
        case 0b0001: // North
            y++;
            break;
        case 0b0010: // East
            x++;
            break;
        case 0b0100: // South
            y--;
            break;
        case 0b1000: // West
            x--;
            break;
        default:
            std::cerr << "Invalid direction!" << std::endl;
            break;
        }
    }
    else
    {
        // Rotate to the first valid move's direction
        rotate(validMoves[0].second);
    }
}

void Mouse::floodFill(App *app)
{
    while (!fillQueue.empty())
        fillQueue.pop();

    const int size = maze.getSize();

    for (int y = 0; y < size; ++y)
    {
        for (int x = 0; x < size; ++x)
        {
            Cell &cell = maze.getCell(x, y);

            if (cell.getIsEndpoint())
            {
                cell.setValue(0);
                fillQueue.push({x, y});
            }
            else
            {
                cell.setValue(-1);
            }
        }
    }

    while (!fillQueue.empty())
    {
        // app->iterate(maze, *this); /* Render the current state of the maze and mouse */

        const auto [x, y] = fillQueue.front();
        fillQueue.pop();

        // std::cout << "Flood filling cell (" << x << ", " << y << ") with value " << maze.getCell(x, y).getValue() << std::endl;

        const int nextValue = maze.getCell(x, y).getValue() + 1;

        for (const auto &[neighbor, direction] : maze.getNeighbors({x, y}))
        {
            if (neighbor->getIsEndpoint())
                continue;

            if (neighbor->getValue() == -1)
            {
                neighbor->setValue(nextValue);
                fillQueue.push({neighbor->getX(),
                                neighbor->getY()});
                if (nextValue > longestDistance)
                {
                    longestDistance = nextValue;
                }
            }
        }

        // app->render();                                               /* Render the current state of the maze and mouse */
        // std::this_thread::sleep_for(std::chrono::milliseconds(50)); /* Slow down the simulation for better visualization */
    }

}

void Mouse::rotate(int newDirection)
{
    direction = newDirection;
}

void Mouse::rotateClockwise()
{
    switch (direction)
    {
    case 0b0001:            // North
        direction = 0b0010; // East
        break;
    case 0b0010:            // East
        direction = 0b0100; // South
        break;
    case 0b0100:            // South
        direction = 0b1000; // West
        break;
    case 0b1000:            // West
        direction = 0b0001; // North
        break;
    default:
        std::cerr << "Invalid direction!" << std::endl;
        break;
    }
    rotations++;
}

void Mouse::rotateCounterClockwise()
{
    switch (direction)
    {
    case 0b0001:            // North
        direction = 0b1000; // West
        break;
    case 0b0010:            // East
        direction = 0b0001; // North
        break;
    case 0b0100:            // South
        direction = 0b0010; // East
        break;
    case 0b1000:            // West
        direction = 0b0100; // South
        break;
    default:
        std::cerr << "Invalid direction!" << std::endl;
        break;
    }
    rotations++;
}

int Mouse::getLongestDistance()
{
    return longestDistance;
}

