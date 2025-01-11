/**
 * @file		Move.cpp
 * @brief		Implementation of the Move class for managing game moves, positions, and board states.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */



#include "move.h"

// Constructor
Move::Move() : from(Position(-1, -1)), to(Position(-1, -1)), eatenPiece(nullptr) {
    // Initialize the board with zeros
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            board[i][j] = 0;
        }
    }
}

// Set the starting position
void Move::setFrom(Position position) {
    from = position;
}

// Get the starting position
Position Move::getFrom() {
    return from;
}

// Set the target position
void Move::setTo(Position position) {
    to = position;
}

// Get the target position
Position Move::getTo() {
    return to;
}

// Set the eaten piece
void Move::setEatenPiece(Node* node) {
    eatenPiece = node;
}

// Get the eaten piece
Node* Move::getEatenPiece() {
    return eatenPiece;
}

// Save the numbers of a given matrix into the board
void Move::saveBoard(const int inputBoard[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            board[i][j] = inputBoard[i][j];
        }
    }
}
