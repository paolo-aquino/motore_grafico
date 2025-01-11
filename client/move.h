/**
 * @file		Move.h
 * @brief		Declaration of the Move class for managing game moves, positions, and board states.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */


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
