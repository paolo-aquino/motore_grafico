#include "move.h"

// Constructor
Move::Move() {
    // Initialize the matrix with nullptr
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            nodeMatrix[i][j] = nullptr;
        }
    }
}

// Copy the state of another matrix into this one
void Move::copyNodeMatrix(Node* sourceMatrix[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (sourceMatrix[i][j]) {
                // Deep copy if Node has a copy constructor
                nodeMatrix[i][j] = new Node(*sourceMatrix[i][j]);
            }
            else {
                nodeMatrix[i][j] = nullptr;
            }
        }
    }
}

// Get a specific node
Node* Move::getNode(int row, int col) const {
    if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE) {
        return nodeMatrix[row][col];
    }
    return nullptr;
}

// Set a specific node
void Move::setNode(int row, int col, Node* node) {
    if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE) {
        nodeMatrix[row][col] = node;
    }
}
