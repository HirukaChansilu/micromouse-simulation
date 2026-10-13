#pragma once

#include <vector>
#include <utility>
#include <queue>
#include "maze/maze.h"
#include <string>
#include <thread>
#include <chrono>

class App;

class Mouse
{
public:
    Mouse(int x, int y, int direction, int mazeSize, std::vector<std::pair<int, int>> endPoints);
    int getX() const;
    int getY() const;
    int getDirection() const;
    void setX(int x);
    void setY(int y);
    void setDirection(int direction);
    Maze &getMaze();
    void addWallAtCurrentPosition(Maze &mainMaze);
    void move();
    void floodFill(App *app);
    int getLongestDistance();

private:
    int x;
    int y;
    int direction; // 4 bits for 4 directions, North = 0b0001, East = 0b0010, South = 0b0100, West = 0b1000
    Maze maze;
    std::queue<std::pair<int, int>> fillQueue;
    int rotations;
    bool isFinished;
    int longestDistance;
    void rotate(int newDirection);
    void rotateClockwise();
    void rotateCounterClockwise();
};