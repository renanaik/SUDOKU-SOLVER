# Beginner-Friendly Sudoku Solver

A simple, framework-free Sudoku Solver project built for college mini-projects or internship tasks. It implements the classic **Backtracking Algorithm** to solve 9x9 Sudoku puzzles.

The project is divided into two entirely separate components:
1. **Frontend UI:** HTML, CSS, and JavaScript.
2. **Backend Logic:** A standalone C++ program.

**Note:** There are no APIs or direct communication between the frontend and the C++ backend. They are separate implementations of the same Sudoku solving logic.

## Folder Structure
```
SUDOKU-SOLVER/
│
├── index.html          # The web interface
├── style.css           # Basic styling for the grid
├── script.js           # JavaScript logic (UI, validation, and solving algorithm)
├── sudoku_solver.cpp   # C++ console-based solver
└── README.md           # Instructions and logic explanation
```

## How to Run

### 1. Running the Frontend (Web UI)
Since it's built using pure HTML, CSS, and JS, you don't need any server.
*   **Method 1:** Double-click `index.html` to open it in any web browser (Chrome, Edge, Firefox, Safari).
*   **Method 2:** Right-click `index.html` and select "Open with..." and choose your browser.

**How to use the UI:**
1. Enter numbers (1-9) into the grid. Leave empty spaces blank.
2. Click the **Solve Puzzle** button.
3. The JavaScript will instantly solve it and display the numbers in blue.
4. Click **Clear / Reset** to start over.

### 2. Running the C++ Backend (Console)
You need a C++ compiler (like `g++`) installed on your computer.
1. Open your terminal or command prompt.
2. Navigate to the folder containing the project:
   ```bash
   cd /path/to/SUDOKU-SOLVER
   ```
3. Compile the program:
   ```bash
   g++ sudoku_solver.cpp -o solver
   ```
4. Run the program:
   *   **On Windows:** `solver.exe`
   *   **On Mac/Linux:** `./solver`
5. The console will print the initial hardcoded puzzle and then print the solved puzzle. You can edit the `board` array inside `sudoku_solver.cpp` to solve different puzzles!

---

## The Logic Explained

### 1. Sudoku Validation Rules
Before we place a number (from 1 to 9) in an empty cell, we must check three rules to ensure it's "safe":
1.  **Row Check:** Does the number already exist in the current horizontal row?
2.  **Column Check:** Does the number already exist in the current vertical column?
3.  **3x3 Subgrid Check:** Does the number already exist in the local 3x3 box?
If all three checks pass, the number is considered "safe" to place.

### 2. What is Recursion?
Recursion is a programming concept where a function **calls itself**. 
Imagine you are searching a maze. You take a step, and from your new position, you apply the exact same "search the maze" logic. In our code, `solveSudoku()` finds a cell, places a number, and then calls `solveSudoku()` again to solve the rest of the board.

### 3. Step-by-Step: The Backtracking Algorithm
Backtracking is like a "trial and error" approach using recursion. Here is exactly how it works:
1.  **Find Empty Cell:** Scan the grid from top-left to bottom-right to find a cell that has `0` (or is blank).
2.  **Try Numbers:** Try placing the number `1`.
3.  **Validate:** Check if `1` follows the Sudoku rules.
4.  **Recurse:** If `1` is safe, place it, and call the function again to solve the next empty cell.
5.  **Hit a Dead End? Backtrack!** 
    *   If we get to a cell where NONE of the numbers (1-9) work, we have made a mistake earlier! 
    *   The function returns `false` to the previous step.
    *   We **backtrack** by removing the number we placed (setting it back to `0`) and trying the *next* possible number (e.g., trying `2` instead of `1`).
6.  **Done:** Once there are no empty cells left, the puzzle is solved!
