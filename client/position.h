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
