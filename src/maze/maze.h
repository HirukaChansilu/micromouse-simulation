#pragma once

#include <vector>
#include <string>
#include "cell/cell.h"

class Maze
{
public:
    Maze(int size);
    int getSize() const;
    std::vector<std::vector<Cell>> &getCells();
    void generateMaze(std::string filename);

private:
    int size;
    std::vector<std::vector<Cell>> cells;
    void printCells() const; // For debugging purposes
};