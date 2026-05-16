// The size of the Sudoku board (9x9)
const SIZE = 9;

// Wait for the HTML document to fully load before running the script
document.addEventListener("DOMContentLoaded", () => {
    createGrid();
});

/**
 * Dynamically create the 9x9 grid of input fields in HTML
 */
function createGrid() {
    const gridElement = document.getElementById("sudoku-grid");
    
    // Create 81 input fields (9 rows * 9 columns)
    for (let i = 0; i < SIZE * SIZE; i++) {
        const input = document.createElement("input");
        input.type = "number"; // Allow only numbers
        input.min = "1";       // Minimum value 1
        input.max = "9";       // Maximum value 9
        input.className = "cell";
        input.id = `cell-${i}`;
        
        // Prevent typing multiple characters
        input.addEventListener("input", function() {
            if (this.value.length > 1) {
                this.value = this.value.slice(0, 1);
            }
        });

        gridElement.appendChild(input);
    }
}

/**
 * Read the current grid from the UI into a 2D array
 */
function readGrid() {
    let board = [];
    let index = 0;
    for (let row = 0; row < SIZE; row++) {
        let currentRow = [];
        for (let col = 0; col < SIZE; col++) {
            const cellValue = document.getElementById(`cell-${index}`).value;
            // If the cell is empty, treat it as 0
            if (cellValue === "") {
                currentRow.push(0);
            } else {
                currentRow.push(parseInt(cellValue));
            }
            index++;
        }
        board.push(currentRow);
    }
    return board;
}

/**
 * Display the solved 2D array back onto the UI
 */
function displayGrid(board) {
    let index = 0;
    for (let row = 0; row < SIZE; row++) {
        for (let col = 0; col < SIZE; col++) {
            const cell = document.getElementById(`cell-${index}`);
            // If the original cell was empty, color the text differently
            if (cell.value === "" && board[row][col] !== 0) {
                cell.value = board[row][col];
                cell.classList.add("solved");
            } else if (board[row][col] !== 0) {
                cell.value = board[row][col];
            }
            index++;
        }
    }
}

/**
 * Clear the grid and reset messages
 */
function resetGrid() {
    for (let i = 0; i < SIZE * SIZE; i++) {
        const cell = document.getElementById(`cell-${i}`);
        cell.value = "";
        cell.classList.remove("solved");
        cell.classList.remove("error");
    }
    showMessage("", "");
}

/**
 * Display a success or error message
 */
function showMessage(text, type) {
    const messageDiv = document.getElementById("message");
    messageDiv.innerText = text;
    messageDiv.className = `message ${type}`; // e.g. "message error" or "message success"
}

/**
 * Main function called when the "Solve Puzzle" button is clicked
 */
function solveSudoku() {
    // 1. Read the input numbers into a 2D array
    let board = readGrid();
    
    // Clear previous highlights and messages
    showMessage("", "");
    let cells = document.querySelectorAll('.cell');
    cells.forEach(c => c.classList.remove('error'));

    // 2. Validate the initial user input
    // If the user entered an invalid puzzle (e.g., duplicate numbers in a row), we stop
    if (!isValidInitialBoard(board)) {
        showMessage("Invalid initial puzzle! Check for duplicates in rows, columns, or 3x3 grids.", "error");
        return;
    }

    // 3. Start the recursive backtracking algorithm
    if (solveBacktracking(board)) {
        // 4. If true is returned, the puzzle is solved. Display the result.
        displayGrid(board);
        showMessage("Puzzle Solved Successfully!", "success");
    } else {
        // If false is returned, no solution exists for the given numbers
        showMessage("No solution exists for this puzzle.", "error");
    }
}

/**
 * The core Backtracking algorithm to solve Sudoku
 * It tries numbers 1-9 in empty cells recursively.
 */
function solveBacktracking(board) {
    for (let row = 0; row < SIZE; row++) {
        for (let col = 0; col < SIZE; col++) {
            // Find an empty cell (represented by 0)
            if (board[row][col] === 0) {
                // Try placing numbers 1 through 9
                for (let num = 1; num <= 9; num++) {
                    // Check if 'num' can be placed at board[row][col]
                    if (isSafe(board, row, col, num)) {
                        board[row][col] = num; // Place the number

                        // Recursively try to solve the rest of the board
                        if (solveBacktracking(board)) {
                            return true; // If successful, keep returning true
                        }

                        // If it didn't lead to a solution, backtrack: remove the number
                        board[row][col] = 0;
                    }
                }
                // If no number from 1-9 works, this path is wrong. Return false to backtrack.
                return false; 
            }
        }
    }
    // If there are no empty cells left, the puzzle is fully solved!
    return true;
}

/**
 * Validation logic: Check if it's safe to place 'num' at board[row][col]
 */
function isSafe(board, row, col, num) {
    // 1. Check Row: Same number should not repeat in the row
    for (let x = 0; x < SIZE; x++) {
        if (board[row][x] === num) {
            return false;
        }
    }

    // 2. Check Column: Same number should not repeat in the column
    for (let x = 0; x < SIZE; x++) {
        if (board[x][col] === num) {
            return false;
        }
    }

    // 3. Check 3x3 Subgrid: Same number should not repeat in the 3x3 box
    let startRow = row - (row % 3);
    let startCol = col - (col % 3);
    for (let i = 0; i < 3; i++) {
        for (let j = 0; j < 3; j++) {
            if (board[i + startRow][j + startCol] === num) {
                return false;
            }
        }
    }

    return true; // Safe to place
}

/**
 * Utility function to validate the user's initial input
 * Ensures they haven't entered duplicates before we even start solving
 */
function isValidInitialBoard(board) {
    for (let row = 0; row < SIZE; row++) {
        for (let col = 0; col < SIZE; col++) {
            let num = board[row][col];
            if (num !== 0) {
                // Temporarily remove the number to check if it's safe against other numbers
                board[row][col] = 0;
                if (!isSafe(board, row, col, num)) {
                    board[row][col] = num; // Put it back
                    
                    // Highlight the error cell
                    let index = row * SIZE + col;
                    document.getElementById(`cell-${index}`).classList.add("error");
                    
                    return false;
                }
                board[row][col] = num; // Put it back
            }
        }
    }
    return true;
}
