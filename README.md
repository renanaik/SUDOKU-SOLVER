# Sudoku Solver (C++ Backend + Web UI)

A beginner-friendly 9×9 Sudoku Solver built in C++ using **Recursion and Backtracking**, with an optional HTML/CSS/JavaScript frontend connected to the C++ backend over HTTP (`http://127.0.0.1:8081`).

## Folder Structure
```
SUDOKU-SOLVER/
│
├── index.html          # Web interface (unchanged UI)
├── style.css           # Styling for the 9x9 grid
├── script.js           # Sends the 9x9 board to the C++ backend
├── sudoku_solver.cpp   # C++ console solver + HTTP backend (--server)
└── README.md           # Instructions and logic explanation
```

## How to Compile

```bash
cd /path/to/SUDOKU-SOLVER
g++ -std=c++17 -O2 -Wall -Wextra sudoku_solver.cpp -o solver
```

## How to Run

### 1. Console Mode (Interactive C++ Terminal)
Run without arguments:
```bash
./solver
```
You can:
1. Enter your own 9×9 Sudoku puzzle row by row (9 integers `0–9` per row, where `0` is an empty cell).
2. Solve the built-in sample puzzle.

Before solving, `isValidInitialBoard()` verifies that all numbers are in `0–9` and checks for duplicates in every row (`isInRow`), column (`isInCol`), and 3×3 subgrid (`isInSubGrid`).

### 2. Web UI Mode (Connected to C++ Backend)
1. Start the C++ backend server:
   ```bash
   ./solver --server
   ```
2. Open `index.html` in your web browser, enter numbers (`1–9`, leave empty cells blank or `0`), and click **Solve Puzzle**.
3. JavaScript sends the 9×9 board to the C++ server (`POST /solve`), which validates and solves it in C++ and returns the result.
