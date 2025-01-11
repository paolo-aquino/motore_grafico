/**
 * @file		Position.h
 * @brief		Declaration of the Position class for representing and comparing 2D coordinates.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#pragma once

class Position {
public:
    int x;
    int y;

    Position();
    Position(int x, int y);

    bool operator==(const Position& other) const;
    bool operator!=(const Position& other) const;
};
