#include "mouse.h"
#include "cell/cell.h"
#include <vector>
#include <iostream>

Mouse::Mouse(int x, int y, int direction, int mazeSize, std::vector<std::pair<int, int>> endPoints)
    : x(x), y(y), direction(direction), maze(mazeSize)
{
    // Initialize the mouse with the given end points
    for (const auto &point : endPoints)
    {
        int endX = point.first;
        int endY = point.second;

        maze.getCell(endX, endY).setValue(0);
        maze.getCell(endX, endY).setIsEndpoint(true);
        fillQueue.push({endX, endY});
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
    if(maze.getCell(x, y).getIsEndpoint())
    {
        std::cout << "Mouse has reached the endpoint!" << std::endl;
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
        floodFill();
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

    // // Move the mouse based on its current direction
    // switch (direction)
    // {
    // case 0b0001: // North
    //     if ((wallBitmask & 0b0001) == 0)
    //     {
    //         if (maze.getCell(x, y).getValue() > maze.getCell(x, y + 1).getValue())
    //         {
    //             y++;
    //             rotations = 0;
    //         }
    //         else
    //         {
    //             rotateClockwise();
    //         }
    //     }
    //     else
    //     {
    //         rotateClockwise();
    //     }
    //     break;
    // case 0b0010: // East
    //     if ((wallBitmask & 0b0010) == 0)
    //     {
    //         if (maze.getCell(x, y).getValue() > maze.getCell(x + 1, y).getValue())
    //         {
    //             x++;
    //             rotations = 0;
    //         }
    //         else
    //         {
    //             rotateClockwise();
    //         }
    //     }
    //     else
    //     {
    //         rotateClockwise();
    //     }
    //     break;
    // case 0b0100: // South
    //     if ((wallBitmask & 0b0100) == 0)
    //     {
    //         if (maze.getCell(x, y).getValue() > maze.getCell(x, y - 1).getValue())
    //         {
    //             y--;
    //             rotations = 0;
    //         }
    //         else
    //         {
    //             rotateClockwise();
    //         }
    //     }
    //     else
    //     {
    //         rotateClockwise();
    //     }
    //     break;
    // case 0b1000: // West
    //     if ((wallBitmask & 0b1000) == 0)
    //     {
    //         if (maze.getCell(x, y).getValue() > maze.getCell(x - 1, y).getValue())
    //         {
    //             x--;
    //             rotations = 0;
    //         }
    //         else
    //         {
    //             rotateClockwise();
    //         }
    //     }
    //     else
    //     {
    //         rotateClockwise();
    //     }
    //     break;
    // default:
    //     std::cerr << "Invalid direction!" << std::endl;
    //     break;
    // }

    // if (rotations >= 4)
    // {
    //     std::cerr << "Mouse is stuck! No valid moves available." << std::endl;
    //     fillQueue.push({x, y});
    //     floodFill();
    //     rotations = 0; // Reset rotations after flood fill
    // }
}

void Mouse::floodFill()
{
    while (!fillQueue.empty())
    {
        std::pair<int, int> current = fillQueue.front();
        fillQueue.pop();

        std::cout << "Processing cell: (" << current.first << ", " << current.second << ")" << std::endl;

        // Process the current cell
        Cell &currentCell = maze.getCell(current.first, current.second);
        int minValue = currentCell.getValue();
        std::vector<std::pair<Cell *, int>> neighbors = maze.getNeighbors(current);

        for (std::pair<Cell *, int> neighbor : neighbors)
        {
            Cell &currentNeighbor = *neighbor.first;

            if ((currentNeighbor.getValue() != -1 && currentNeighbor.getValue() < minValue) || (currentCell.getValue() == -1 && currentNeighbor.getValue() != -1))
            {
                minValue = currentNeighbor.getValue();
            }

            if (!currentNeighbor.getVisited() && !currentNeighbor.getIsEndpoint())
            {
                fillQueue.push({currentNeighbor.getX(), currentNeighbor.getY()});
            }
        }

        if (!currentCell.getVisited() && !currentCell.getIsEndpoint())
        {
            currentCell.setValue(minValue + 1);
            currentCell.setVisited(true);
        }
    }

    for (int y = 0; y < maze.getSize(); ++y)
    {
        for (int x = 0; x < maze.getSize(); ++x)
        {
            maze.getCell(x, y).setVisited(false); // Reset visited status for future flood fill operations
        }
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