#include "Sudoku.h"

#include <iostream>
#include <string>
#include <sstream>

namespace {

int readInteger(const std::string& prompt) {
    while (true) {
        std::cout << prompt;

        std::string input;
        std::getline(std::cin, input);

        std::stringstream stream(input);

        int value;
        char extra;

        // Accept input only if it contains exactly one integer.
        if (stream >> value && !(stream >> extra)) {
            return value;
        }

        std::cout << "Invalid input. Please enter an integer.\n";
    }
}

int readRange(
    const std::string& prompt,
    int minimum,
    int maximum
) {
    while (true) {
        int value = readInteger(prompt);

        if (value >= minimum && value <= maximum) {
            return value;
        }

        std::cout
            << "Value must be between "
            << minimum
            << " and "
            << maximum
            << ".\n";
    }
}

void displayMenu() {
    std::cout << "=================================\n";
    std::cout << "          SUDOKU GAME\n";
    std::cout << "=================================\n";
    std::cout << "1. Make Move\n";
    std::cout << "2. Undo Move\n";
    std::cout << "3. Solve Sudoku\n";
    std::cout << "4. Check Solution\n";
    std::cout << "5. Display Board\n";
    std::cout << "6. Exit\n";
    std::cout << "=================================\n";
}

void makePlayerMove(Sudoku& sudoku) {
    std::cout << "\n--- Make Move ---\n";

    int row = readRange("Enter row (1-9): ", 1, 9);
    int col = readRange("Enter column (1-9): ", 1, 9);
    int value = readRange("Enter value (1-9): ", 1, 9);

    // Convert user input from 1-based to 0-based.
    --row;
    --col;

    if (sudoku.isFixedCell(row, col)) {
        std::cout << "That cell is fixed and cannot be modified.\n";
        return;
    }

    if (sudoku.makeMove(row, col, value)) {
        std::cout << "Move accepted.\n";
    } else {
        std::cout
            << "Invalid Sudoku move.\n"
            << "The value conflicts with the row, column, or 3x3 box.\n";
    }
}

void undoPlayerMove(Sudoku& sudoku) {
    std::cout << "\n--- Undo Move ---\n";

    if (sudoku.undoMove()) {
        std::cout << "Last move has been undone.\n";
    } else {
        std::cout << "There are no player moves to undo.\n";
    }
}

void solveSudoku(Sudoku& sudoku) {
    std::cout << "\n--- Solve Sudoku ---\n";

    if (sudoku.isSolved()) {
        std::cout << "The Sudoku is already solved.\n";
        return;
    }

    if (sudoku.solve()) {
        std::cout << "Sudoku solved successfully.\n";
        sudoku.displayBoard();
    } else {
        std::cout << "No solution exists for this Sudoku.\n";
    }
}

void checkSolution(const Sudoku& sudoku) {
    std::cout << "\n--- Check Solution ---\n";

    if (sudoku.isSolved()) {
        std::cout
            << "=================================\n"
            << "       CONGRATULATIONS!\n"
            << "     Sudoku Solved Successfully\n"
            << "=================================\n";
    } else {
        std::cout
            << "The Sudoku is not solved yet.\n"
            << "Some cells are empty or the constraints are invalid.\n";
    }
}

} // namespace

int main() {
    Sudoku sudoku;

    std::cout << "=================================\n";
    std::cout << "      WELCOME TO SUDOKU\n";
    std::cout << "=================================\n";

    sudoku.displayBoard();

    while (true) {
        if (sudoku.isSolved()) {
            std::cout
                << "=================================\n"
                << "       CONGRATULATIONS!\n"
                << "     Sudoku Solved Successfully\n"
                << "=================================\n";

            break;
        }

        displayMenu();

        int choice = readRange("Enter choice: ", 1, 6);

        switch (choice) {
            case 1:
                makePlayerMove(sudoku);
                break;

            case 2:
                undoPlayerMove(sudoku);
                break;

            case 3:
                solveSudoku(sudoku);
                break;

            case 4:
                checkSolution(sudoku);
                break;

            case 5:
                sudoku.displayBoard();
                break;

            case 6:
                std::cout << "Thank you for playing Sudoku!\n";
                return 0;
        }

        std::cout << "\n";
    }

    return 0;
}