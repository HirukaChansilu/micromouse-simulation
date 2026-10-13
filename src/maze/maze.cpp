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

void Maze::loadMaze(std::string filename)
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

    // printCells(); // For debugging purposes
}

void Maze::saveMaze(const std::string &filename)
{
    std::ofstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open the file for writing!" << std::endl;
        return;
    }

    for (int y = 0; y < size; ++y)
    {
        for (int x = 0; x < size; ++x)
        {
            file << cells[y][x].getWalls() << " ";
        }
        file << "\n";
    }

    file.close();
}

void Maze::addWall(int x, int y, unsigned int wallBitmask)
{
    cells[y][x].setWalls(cells[y][x].getWalls() | wallBitmask);

    if (wallBitmask & 0b0001) // North wall
    {
        if (y < size - 1)
        {
            cells[y + 1][x].setWalls(cells[y + 1][x].getWalls() | 0b0100); // Add South wall to the cell above
        }
    }

    if (wallBitmask & 0b0010) // East wall
    {
        if (x < size - 1)
        {
            cells[y][x + 1].setWalls(cells[y][x + 1].getWalls() | 0b1000); // Add West wall to the cell to the right
        }
    }

    if (wallBitmask & 0b0100) // South wall
    {
        if (y > 0)
        {
            cells[y - 1][x].setWalls(cells[y - 1][x].getWalls() | 0b0001); // Add North wall to the cell below
        }
    }

    if (wallBitmask & 0b1000) // West wall
    {
        if (x > 0)
        {
            cells[y][x - 1].setWalls(cells[y][x - 1].getWalls() | 0b0010); // Add East wall to the cell to the left
        }
    }
}

std::vector<std::pair<Cell *, int>> Maze::getNeighbors(std::pair<int,int> cell) 
{
    std::vector<std::pair<Cell *, int>> neighbors;
    int x = cell.first;
    int y = cell.second;
    Cell &currentCell = getCell(x, y);
    int walls = currentCell.getWalls();

    // North
    if (y < size - 1 && (walls & 0b0001) == 0)
    {
        neighbors.push_back({&cells[y + 1][x], 0b0001});
    }

    // East
    if (x < size - 1 && (walls & 0b0010) == 0)
    {
        neighbors.push_back({&cells[y][x + 1], 0b0010});
    }

    // South
    if (y > 0 && (walls & 0b0100) == 0)
    {
        neighbors.push_back({&cells[y - 1][x], 0b0100});
    }

    // West
    if (x > 0 && (walls & 0b1000) == 0)
    {
        neighbors.push_back({&cells[y][x - 1], 0b1000});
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