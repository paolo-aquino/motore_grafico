/**
 * @file		Position.cpp
 * @brief		Implementation of the Position class for representing and comparing 2D coordinates.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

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
