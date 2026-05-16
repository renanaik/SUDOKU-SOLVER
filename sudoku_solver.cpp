#include <iostream>
using namespace std;

// Size of the Sudoku board
const int SIZE = 9;

// Function declarations
void printBoard(int board[SIZE][SIZE]);
bool solveSudoku(int board[SIZE][SIZE]);
bool isSafe(int board[SIZE][SIZE], int row, int col, int num);

int main() {
    // We represent the Sudoku board as a 2D array.
    // 0 represents an empty cell.
    // This is a sample puzzle. You can change the numbers to test other puzzles.
    int board[SIZE][SIZE] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    cout << "--- Initial Sudoku Puzzle ---" << endl;
    printBoard(board);
    cout << endl;

    // Call the Backtracking algorithm
    // If it returns true, the puzzle is solved and the board is updated
    if (solveSudoku(board)) {
        cout << "--- Solved Sudoku ---" << endl;
        printBoard(board);
    } else {
        // If it returns false, the initial puzzle has no valid solution
        cout << "No solution exists for this puzzle!" << endl;
    }

    return 0;
}

/**
 * The core Backtracking algorithm using Recursion to solve the Sudoku.
 * 
 * Recursion is a programming technique where a function calls itself to solve smaller instances 
 * of the same problem. Here, the function tries a number, and then "calls itself" to try 
 * solving the REST of the board.
 */
bool solveSudoku(int board[SIZE][SIZE]) {
    // Step 1: Find an empty cell
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            
            // Check if the current cell is empty (0)
            if (board[row][col] == 0) {
                
                // Step 2: Try numbers from 1 to 9
                for (int num = 1; num <= 9; num++) {
                    
                    // Step 3: Check validity before placing numbers
                    if (isSafe(board, row, col, num)) {
                        
                        // If safe, temporarily place the number on the board
                        board[row][col] = num;
                        
                        // Step 4: Recursively solve the rest of the puzzle
                        // The function calls ITSELF with the new updated board
                        if (solveSudoku(board)) {
                            return true; // We found the correct path!
                        }
                        
                        // Step 5: Backtrack!
                        // If solveSudoku returned false, it means our placement of 'num' 
                        // led to a dead end later on. We remove 'num' (set it back to 0) 
                        // and the loop will try the next number.
                        board[row][col] = 0;
                    }
                }
                
                // If we tried all numbers 1-9 and none worked, this path is completely wrong.
                // Return false to tell the previous function call to backtrack.
                return false; 
            }
        }
    }
    
    // Base Case for Recursion: 
    // If loops finish without finding ANY empty cell (0), the board is full and solved!
    return true;
}

/**
 * Sudoku validation rules logic.
 * Checks if a specific 'num' can be placed at board[row][col].
 */
bool isSafe(int board[SIZE][SIZE], int row, int col, int num) {
    // Rule 1: Same number should not repeat in a row
    for (int x = 0; x < SIZE; x++) {
        if (board[row][x] == num) {
            return false;
        }
    }

    // Rule 2: Same number should not repeat in a column
    for (int x = 0; x < SIZE; x++) {
        if (board[x][col] == num) {
            return false;
        }
    }

    // Rule 3: Same number should not repeat in a 3x3 subgrid
    // Calculate the top-left starting indices of the 3x3 box
    int startRow = row - (row % 3);
    int startCol = col - (col % 3);
    
    // Check the 3x3 block
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }

    // If it passes all rules, it is safe to place the number
    return true;
}

/**
 * Helper function to print the 2D array neatly
 */
void printBoard(int board[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        // Add horizontal dividers for 3x3 blocks
        if (row > 0 && row % 3 == 0) {
            cout << "---------------------" << endl;
        }
        
        for (int col = 0; col < SIZE; col++) {
            // Add vertical dividers for 3x3 blocks
            if (col > 0 && col % 3 == 0) {
                cout << "| ";
            }
            
            // Print the number (or '.' if it's 0 to look cleaner)
            if (board[row][col] == 0) {
                cout << ". ";
            } else {
                cout << board[row][col] << " ";
            }
        }
        cout << endl;
    }
}
