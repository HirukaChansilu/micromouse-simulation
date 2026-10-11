#include <iostream>
#include <fstream>
#include <string>
#include <bitset>
#include "cell/cell.h"
#include "maze.h"

Maze::Maze(int size) : size(size)
{
    cells.resize(size);

    for (int y = 0; y < size; ++y)
    {
        cells[y].reserve(size);
        for (int x = 0; x < size; ++x)
        {
            cells[y].emplace_back(x, y);
        }
    }
}

int Maze::getSize() const
{
    return size;
}

std::vector<std::vector<Cell>> &Maze::getCells()
{
    return cells;
}

Cell &Maze::getCell(int x, int y)
{
    return cells[y][x];
}

void Maze::generateMaze(std::string filename)
{
    std::ifstream file(filename);

    if (!file.is_open())
    {
        std::cerr << "Error: Could not open the file!" << std::endl;
        return;
    }

    int bitmask;
    int x = 0;
    int y = 0;

    while (file >> bitmask)
    {
        cells[y][x].setWalls(bitmask);

        ++x;
        if (x >= size)
        {
            x = 0;
            ++y;
        }
    }

    file.close();

    printCells(); // For debugging purposes
}

std::vector<Cell *> Maze::getNeighbors(std::pair<int,int> cell) 
{
    std::vector<Cell *> neighbors;
    int x = cell.first;
    int y = cell.second;
    Cell &currentCell = getCell(x, y);
    int walls = currentCell.getWalls();

    // North
    if (y < size - 1 && (walls & 0b0001) == 0)
    {
        neighbors.push_back(&cells[y + 1][x]);
    }

    // East
    if (x < size - 1 && (walls & 0b0010) == 0)
    {
        neighbors.push_back(&cells[y][x + 1]);
    }

    // South
    if (y > 0 && (walls & 0b0100) == 0)
    {
        neighbors.push_back(&cells[y - 1][x]);
    }

    // West
    if (x > 0 && (walls & 0b1000) == 0)
    {
        neighbors.push_back(&cells[y][x - 1]);
    }

    return neighbors;
}

void Maze::printCells() const
{
    for (const auto &row : cells)
    {
        for (const auto &cell : row)
        {
            std::cout << "Cell (" << cell.getX() << ", " << cell.getY() << ") - Walls: " << std::bitset<4>(cell.getWalls()) << std::endl;
        }
    }
}