// The size of the Sudoku board (9x9)
const SIZE = 9;
const API_BASE_URL = "http://127.0.0.1:8081";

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
            const cellValue = String(document.getElementById(`cell-${index}`).value).trim();
            // If the cell is empty, treat it as 0
            if (cellValue === "") {
                currentRow.push(0);
            } else {
                const parsed = Number(cellValue);
                currentRow.push(Number.isInteger(parsed) ? parsed : -1);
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
            // If the original cell was empty or 0, color the solved text differently
            if ((cell.value === "" || cell.value === "0") && board[row][col] !== 0) {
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
 * Main function called when the "Solve Puzzle" button is clicked.
 * Sends the 9x9 board to the C++ backend for validation and backtracking solving.
 */
async function solveSudoku() {
    // 1. Read the input numbers into a 2D array
    const board = readGrid();

    // Clear previous highlights and messages
    showMessage("", "");
    const cells = document.querySelectorAll(".cell");
    cells.forEach(c => c.classList.remove("error"));

    // 2. Send the puzzle to the C++ backend
    try {
        const response = await fetch(`${API_BASE_URL}/solve`, {
            method: "POST",
            headers: {
                "Content-Type": "application/json"
            },
            body: JSON.stringify({ board })
        });

        const data = await response.json();

        if (data.success) {
            displayGrid(data.board);
            showMessage(data.message, "success");
        } else {
            if (typeof data.errorRow === "number" && typeof data.errorCol === "number" &&
                data.errorRow >= 0 && data.errorCol >= 0) {
                const index = data.errorRow * SIZE + data.errorCol;
                document.getElementById(`cell-${index}`).classList.add("error");
            }
            showMessage(data.message, "error");
        }
    } catch (error) {
        showMessage("Unable to reach the C++ backend. Start it with './solver --server'.", "error");
    }
}
