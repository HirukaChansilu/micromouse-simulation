#pragma once

#include <vector>
#include <string>
#include <utility>
#include "cell/cell.h"

class Maze
{
public:
    Maze(int size);
    int getSize() const;
    std::vector<std::vector<Cell>> &getCells();
    Cell &getCell(int x, int y);
    void generateMaze(std::string filename);
    void addWall(int x, int y, unsigned int wallBitmask);
    std::vector<std::pair<Cell *, int>> getNeighbors(std::pair<int, int> cell);

private:
    int size;
    std::vector<std::vector<Cell>> cells;
    void printCells() const; // For debugging purposes
};