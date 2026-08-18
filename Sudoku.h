#ifndef SUDOKU_H
#define SUDOKU_H

#include <array>
#include <stack>

class Sudoku {
public:
    static constexpr int SIZE = 9;
    static constexpr int BOX_SIZE = 3;

    struct Move {
        int row;
        int col;
        int value;
    };

    Sudoku();

    // Board operations
    void initializePuzzle();
    void displayBoard() const;

    // Validation
    bool isValidMove(int row, int col, int value) const;

    // Player operations
    bool makeMove(int row, int col, int value);
    bool undoMove();

    // Game state
    bool isSolved() const;

    // Solver
    bool solve();

    // Utility
    bool isFixedCell(int row, int col) const;
    bool isInsideBoard(int row, int col) const;

private:
    using Board = std::array<std::array<int, SIZE>, SIZE>;

    Board board{};
    Board originalBoard{};

    // Bitmasks
    std::array<int, SIZE> rowMask{};
    std::array<int, SIZE> colMask{};
    std::array<int, SIZE> boxMask{};

    // Stores player moves for undo
    std::stack<Move> moveHistory;

    static constexpr int FULL_MASK = 0x3FE;
    // Binary:
    // 0x3FE = 1111111110
    // Bits 1 through 9 are set.

    int getBoxIndex(int row, int col) const;

    // Bitmask operations
    void initializeMasks();
    bool isUsed(int mask, int value) const;
    void setMask(int row, int col, int value);
    void unsetMask(int row, int col, int value);

    // Solver helpers
    bool solveRecursive();
    bool findEmptyCell(int& row, int& col) const;

    // Constraint checking for solver
    bool canPlace(int row, int col, int value) const;
};

#endif