#include "cell.h"

Cell::Cell(int cell_x, int cell_y) 
    : x(cell_x), y(cell_y), value(-1), walls(0), visited(false)
{
}

int Cell::getX() const {
    return x;
}

int Cell::getY() const {
    return y;
}

int Cell::getValue() const {
    return value;
}

void Cell::setValue(int newValue) {
    value = newValue;
}

unsigned int Cell::getWalls() const {
    return walls;
}

void Cell::setWalls(unsigned int newWalls) {
    walls = newWalls;
}

bool Cell::getVisited() const {
    return visited;
}

void Cell::setVisited(bool newVisited) {
    visited = newVisited;
}

bool Cell::getIsEndpoint() const {
    return isEndpoint;
}

void Cell::setIsEndpoint(bool isEndpoint) {
    this->isEndpoint = isEndpoint;
}