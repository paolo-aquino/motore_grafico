#pragma once

#include "engine.h"
#include "position.h"
#include <iostream>
using namespace Eng;

class Move
{
public:
    static const int BOARD_SIZE = 8;

    // Constructor
    Move();

    void setFrom(Position position);
    Position getFrom();
    void setTo(Position position);
    Position getTo();

    void setEatenPiece(Node* node);
    Node* getEatenPiece();

    void saveBoard(const int inputBoard[BOARD_SIZE][BOARD_SIZE]);

    int board[BOARD_SIZE][BOARD_SIZE];

private:
    Position from;
    Position to;
    Node* eatenPiece;
};
