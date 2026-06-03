#include <iostream>

using namespace std;

// Define the size of the Sudoku grid (9x9)
#define N 9

// Function to print the Sudoku grid in a well-formatted layout
void printGrid(int grid[N][N]) {
    for (int row = 0; row < N; row++) {
        // Print horizontal divider after every 3 rows
        if (row % 3 == 0 && row != 0) {
            cout << "---------------------\n";
        }
        for (int col = 0; col < N; col++) {
            // Print vertical divider after every 3 columns
            if (col % 3 == 0 && col != 0) {
                cout << "| ";
            }
            cout << grid[row][col] << " ";
        }
        cout << "\n";
    }
}

// Function to check if it is safe to assign a number to the given row and column
bool isSafe(int grid[N][N], int row, int col, int num) {
    // Check if the number already exists in the current row
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num) return false;
    }

    // Check if the number already exists in the current column
    for (int x = 0; x < N; x++) {
        if (grid[x][col] == num) return false;
    }

    // Check if the number already exists in the specific 3x3 sub-grid
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) return false;
        }
    }

    // Return true if it is safe to place the number
    return true;
}

// Core recursive Backtracking function to solve the Sudoku puzzle
bool solveSudoku(int grid[N][N]) {
    int row = -1;
    int col = -1;
    bool isEmpty = false;

    // Search the grid to find the first unassigned empty cell (represented by 0)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 0) {
                row = i;
                col = j;
                isEmpty = true;
                break;
            }
        }
        if (isEmpty) break;
    }

    // If there is no empty cell left, the Sudoku is completely solved
    if (!isEmpty) return true;

    // Try placing numbers from 1 to 9 in the empty cell
    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            // Make a tentative assignment
            grid[row][col] = num;

            // Recursively attempt to solve the rest of the grid
            if (solveSudoku(grid)) return true;

            // If the assignment doesn't lead to a solution, undo it (Backtrack)
            grid[row][col] = 0;
        }
    }
    // Return false to trigger backtracking from previous decisions
    return false; 
}

int main() {
    cout << "=================================\n";
    cout << "     CodeAlpha Sudoku Solver     \n";
    cout << "=================================\n\n";

    // A sample 9x9 Sudoku grid layout (where 0 represents empty cells)
    int grid[N][N] = {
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

    cout << "Original Unsolved Sudoku Board:\n";
    printGrid(grid);
    cout << "\nSolving the puzzle, please wait...\n\n";

    if (solveSudoku(grid)) {
        cout << "Successfully Solved Sudoku Board:\n";
        printGrid(grid);
    } else {
        cout << "No solution exists for this Sudoku puzzle.\n";
    }

    return 0;
}