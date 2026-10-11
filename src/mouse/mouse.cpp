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
        maze.getCell(endX, endY).setVisited(true);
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

void Mouse::floodFill()
{
    while (!fillQueue.empty())
    {
        std::pair<int, int> current = fillQueue.front();
        fillQueue.pop();

        // Process the current cell
        Cell &currentCell = maze.getCell(current.first, current.second);
        int minValue = currentCell.getValue();
        std::vector<Cell *> neighbors = maze.getNeighbors(current);

        for (Cell *neighbor : neighbors)
        {
            Cell &currentNeighbor = *neighbor;

            if ((currentNeighbor.getValue() != -1 && currentNeighbor.getValue() < minValue) || (currentCell.getValue() == -1 && currentNeighbor.getValue() != -1))
            {
                minValue = currentNeighbor.getValue();
            }

            if (!currentNeighbor.getVisited())
            {
                fillQueue.push({currentNeighbor.getX(), currentNeighbor.getY()});
            }
        }

        if (!currentCell.getVisited())
        {
            currentCell.setValue(minValue + 1);
            currentCell.setVisited(true);
        }
    }
}