#include "Sudoku.h"

#include <iostream>
#include <iomanip>

Sudoku::Sudoku() {
    initializePuzzle();
}

void Sudoku::initializePuzzle() {
    board = {{
        {{5, 3, 0, 0, 7, 0, 0, 0, 0}},
        {{6, 0, 0, 1, 9, 5, 0, 0, 0}},
        {{0, 9, 8, 0, 0, 0, 0, 6, 0}},

        {{8, 0, 0, 0, 6, 0, 0, 0, 3}},
        {{4, 0, 0, 8, 0, 3, 0, 0, 1}},
        {{7, 0, 0, 0, 2, 0, 0, 0, 6}},

        {{0, 6, 0, 0, 0, 0, 2, 8, 0}},
        {{0, 0, 0, 4, 1, 9, 0, 0, 5}},
        {{0, 0, 0, 0, 8, 0, 0, 7, 9}}
    }};

    originalBoard = board;

    while (!moveHistory.empty()) {
        moveHistory.pop();
    }

    initializeMasks();
}

void Sudoku::initializeMasks() {
    rowMask.fill(0);
    colMask.fill(0);
    boxMask.fill(0);

    for (int row = 0; row < SIZE; ++row) {
        for (int col = 0; col < SIZE; ++col) {
            int value = board[row][col];

            if (value != 0) {
                setMask(row, col, value);
            }
        }
    }
}

int Sudoku::getBoxIndex(int row, int col) const {
    return (row / BOX_SIZE) * BOX_SIZE + (col / BOX_SIZE);
}

bool Sudoku::isInsideBoard(int row, int col) const {
    return row >= 0 && row < SIZE &&
           col >= 0 && col < SIZE;
}

bool Sudoku::isFixedCell(int row, int col) const {
    if (!isInsideBoard(row, col)) {
        return false;
    }

    return originalBoard[row][col] != 0;
}

bool Sudoku::isUsed(int mask, int value) const {
    return (mask & (1 << value)) != 0;
}

void Sudoku::setMask(int row, int col, int value) {
    int bit = 1 << value;
    int box = getBoxIndex(row, col);

    rowMask[row] |= bit;
    colMask[col] |= bit;
    boxMask[box] |= bit;
}

void Sudoku::unsetMask(int row, int col, int value) {
    int bit = 1 << value;
    int box = getBoxIndex(row, col);

    rowMask[row] ^= bit;
    colMask[col] ^= bit;
    boxMask[box] ^= bit;
}

bool Sudoku::canPlace(int row, int col, int value) const {
    if (!isInsideBoard(row, col)) {
        return false;
    }

    if (value < 1 || value > 9) {
        return false;
    }

    int box = getBoxIndex(row, col);

    if (isUsed(rowMask[row], value)) {
        return false;
    }

    if (isUsed(colMask[col], value)) {
        return false;
    }

    if (isUsed(boxMask[box], value)) {
        return false;
    }

    return true;
}

bool Sudoku::isValidMove(int row, int col, int value) const {
    if (!isInsideBoard(row, col)) {
        return false;
    }

    if (value < 1 || value > 9) {
        return false;
    }

    // Fixed cells cannot be changed.
    if (isFixedCell(row, col)) {
        return false;
    }

    // Player can only place a value in an empty cell.
    if (board[row][col] != 0) {
        return false;
    }

    return canPlace(row, col, value);
}

bool Sudoku::makeMove(int row, int col, int value) {
    if (!isValidMove(row, col, value)) {
        return false;
    }

    board[row][col] = value;

    setMask(row, col, value);

    moveHistory.push({row, col, value});

    return true;
}

bool Sudoku::undoMove() {
    if (moveHistory.empty()) {
        return false;
    }

    Move lastMove = moveHistory.top();
    moveHistory.pop();

    board[lastMove.row][lastMove.col] = 0;

    unsetMask(
        lastMove.row,
        lastMove.col,
        lastMove.value
    );

    return true;
}

void Sudoku::displayBoard() const {
    std::cout << "\n";
    std::cout << "+-------+-------+-------+\n";

    for (int row = 0; row < SIZE; ++row) {
        std::cout << "| ";

        for (int col = 0; col < SIZE; ++col) {
            int value = board[row][col];

            if (value == 0) {
                std::cout << ".";
            } else {
                std::cout << value;
            }

            std::cout << " ";

            if ((col + 1) % BOX_SIZE == 0) {
                std::cout << "| ";
            }
        }

        std::cout << "\n";

        if ((row + 1) % BOX_SIZE == 0) {
            std::cout << "+-------+-------+-------+\n";
        }
    }

    std::cout << "\n";
}

bool Sudoku::findEmptyCell(int& row, int& col) const {
    for (row = 0; row < SIZE; ++row) {
        for (col = 0; col < SIZE; ++col) {
            if (board[row][col] == 0) {
                return true;
            }
        }
    }

    return false;
}

bool Sudoku::solveRecursive() {
    int row;
    int col;

    // Base case:
    // No empty cells means the Sudoku is solved.
    if (!findEmptyCell(row, col)) {
        return true;
    }

    // Try every possible value.
    for (int value = 1; value <= 9; ++value) {

        if (!canPlace(row, col, value)) {
            continue;
        }

        // Choice
        board[row][col] = value;
        setMask(row, col, value);

        // Recursive exploration
        if (solveRecursive()) {
            return true;
        }

        // Backtrack
        board[row][col] = 0;
        unsetMask(row, col, value);
    }

    // No value worked.
    return false;
}

bool Sudoku::solve() {
    return solveRecursive();
}

bool Sudoku::isSolved() const {
    // Every cell must contain a value.
    for (int row = 0; row < SIZE; ++row) {
        for (int col = 0; col < SIZE; ++col) {
            if (board[row][col] == 0) {
                return false;
            }
        }
    }

    // Every row must contain 1-9.
    for (int row = 0; row < SIZE; ++row) {
        if (rowMask[row] != FULL_MASK) {
            return false;
        }
    }

    // Every column must contain 1-9.
    for (int col = 0; col < SIZE; ++col) {
        if (colMask[col] != FULL_MASK) {
            return false;
        }
    }

    // Every 3x3 box must contain 1-9.
    for (int box = 0; box < SIZE; ++box) {
        if (boxMask[box] != FULL_MASK) {
            return false;
        }
    }

    return true;
}