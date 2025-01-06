#include "position.h"

// Default constructor
Position::Position() : x(0), y(0) {}

// Parameterized constructor
Position::Position(int x, int y) : x(x), y(y) {}

// Equality operator
bool Position::operator==(const Position& other) const {
    return x == other.x && y == other.y;
}

// Inequality operator
bool Position::operator!=(const Position& other) const {
    return !(*this == other);
}
