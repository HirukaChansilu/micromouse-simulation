#pragma once

class Cell
{
public:
    Cell(int cell_x, int cell_y);
    int getX() const;
    int getY() const;
    int getValue() const;
    void setValue(int newValue);
    unsigned int getWalls() const;
    void setWalls(unsigned int newWalls);
    bool getVisited() const;
    void setVisited(bool newVisited);

private:
    int x;
    int y;
    int value;
    bool visited;
    unsigned int walls; // 4 bits for 4 walls, North = 0b0001, East = 0b0010, South = 0b0100, West = 0b1000
    void floodFill();
};