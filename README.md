# Sudoku Game — C++ DSA Project

A console-based Sudoku game and solver built in **C++17** to practice and demonstrate core **Data Structures and Algorithms** concepts.

## Features

- 9×9 Sudoku board
- Make and validate player moves
- Undo moves using a **Stack**
- Automatic Sudoku solver
- **Recursion and Backtracking**
- **Bitmask-based constraint checking**
- Solution validation
- CLI-based user interface
- Object-Oriented design

## DSA Concepts

| Concept | Usage |
|---|---|
| 2D Matrix | Sudoku board |
| Stack | Undo functionality |
| Recursion | Sudoku solver |
| Backtracking | Exploring possible solutions |
| Bitmasks | Fast row, column, and box validation |
| OOP | `Sudoku` class and encapsulation |

## Project Structure
```text
Sudoku-Game/
│
├── main.cpp        # CLI and user interaction
├── Sudoku.h        # Sudoku class declaration
├── Sudoku.cpp      # Game logic and solver
├── README.md
└── .gitignore
```

## How It Works

The Sudoku solver uses **recursion and backtracking** to find a valid solution.
```text
Find empty cell
      ↓
Try values 1–9
      ↓
Check constraints
      ↓
Place valid value
      ↓
Recursively solve
      ↓
If it fails → Backtrack
```
Constraint checking is optimized using bitmasks for rows, columns, and 3×3 boxes.
Player moves are stored in a stack, allowing the most recent move to be undone first.

## Run the Project

### Compile
```bash
g++ -std=c++17 main.cpp Sudoku.cpp -o sudoku
```
### Run
```bash
./sudoku
```
## Game Menu
```text
1. Make Move
2. Undo Move
3. Solve Sudoku
4. Check Solution
5. Display Board
6. Exit
```
### Example
```text
Enter choice: 1

--- Make Move ---
Enter row (1-9): 4
Enter column (1-9): 2
Enter value (1-9): 5
```
Move accepted.

## Future Improvements
- Multiple difficulty levels
- Random puzzle generation
- Hints
- Timer and scoring
- Unit tests
- GUI version

## Author
Nisha
[LinkedIn](https://www.linkedin.com/in/nisha-prajapat/)
C++ / DSA Learning Project
