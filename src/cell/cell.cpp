#include "cell.h"

Cell::Cell(int cell_x, int cell_y) 
    : x(cell_x), y(cell_y), value(0), walls(0)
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

