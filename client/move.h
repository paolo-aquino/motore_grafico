#pragma once

#include "engine.h"
#include <iostream>
using namespace Eng;

class Move
{
public:
    // Static constant for board size
    static const int BOARD_SIZE = 8;

    // Constructor
    Move();

    // Copy the state of another matrix into this one
    void copyNodeMatrix(Node* sourceMatrix[BOARD_SIZE][BOARD_SIZE]);

    // Get a specific node
    Node* getNode(int row, int col) const;

    // Set a specific node
    void setNode(int row, int col, Node* node);


private:
    Node* nodeMatrix[BOARD_SIZE][BOARD_SIZE]; // BOARD_SIZE x BOARD_SIZE matrix
};
