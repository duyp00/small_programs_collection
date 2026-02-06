#include <stdio.h>
#include <stdbool.h>

// Define the size of the sudoku grid
#define N 9

void printGrid(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            printf("%d ", grid[i][j]);
        printf("\n");
    }
}

bool isSafeInRow(int grid[N][N], int row, int num) {
    for (int col = 0; col < N; col++)
        if (grid[row][col] == num)
            return false;
    return true;
}

bool isSafeInCol(int grid[N][N], int col, int num) {
    for (int row = 0; row < N; row++)
        if (grid[row][col] == num)
            return false;
    return true;
}

bool isSafeInSubgrid(int grid[N][N], int row, int col, int num) {
    int rowStart = row - row % 3;
    int colStart = col - col % 3;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (grid[i + rowStart][j + colStart] == num)
                return false;
    return true;
}

// A function to check if a given number is safe for a given cell
bool isSafe(int grid[N][N], int row, int col, int num) {
    return isSafeInRow(grid, row, num) &&
           isSafeInCol(grid, col, num) &&
           isSafeInSubgrid(grid, row, col, num);
}

bool findEmptyCell(int grid[N][N], int *row, int *col) {
    for (*row = 0; *row < N; (*row)++)
        for (*col = 0; *col < N; (*col)++)
            if (grid[*row][*col] == 0)
                return true;
    return false;
}

// A function to solve the sudoku puzzle using backtracking
bool solveSudoku(int grid[N][N]) {
    int row, col;

    // If there is no empty cell, the puzzle is solved
    if (!findEmptyCell(grid, &row, &col))
        return true;

    // Try numbers from 1 to 9 in the empty cell
    for (int num = 1; num <= 9; num++) {
        // If the number is safe, place it in the cell
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;

            // Once all cells are filled, terminate the base call by sequentially returning 'true' from the inner most call backward
            if (solveSudoku(grid))
                return true;

            // If a branch solution fails, backtrack and reset the cell
            grid[row][col] = 0;
        }
    }

    // If no solution is possible, return false
    return false;
}

void createPuzzle(int grid[N][N]) {
    int row, col, num;
    char choice;

    // Initialize the grid with zeros
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            grid[i][j] = 0;

    printf("Do you want to fill a cell? (y/n): ");
    scanf("\n%c", &choice);

    while (choice == 'y' || choice == 'Y') {
        printf("Enter the row (1-9): ");
        scanf("%d", &row);
        printf("Enter the column (1-9): ");
        scanf("%d", &col);
        printf("Enter the number (1-9): ");
        scanf("%d", &num);

        if (row < 1 || row > 9 || col < 1 || col > 9 || num < 1 || num > 9) {
            printf("Invalid input. Please try again.\n");
        }
        else {
            grid[row - 1][col - 1] = num;
        }

        printf("Do you want to fill another cell? (y/n): ");
        scanf("\n%c", &choice);
    }
}

int main() {
    int grid[N][N];

    createPuzzle(grid);

    printf("The puzzle you entered is:\n");
    printGrid(grid);

    if (solveSudoku(grid) == true) {
        printf("The solution is:\n");
        printGrid(grid);
    }
    else {
        printf("No solution exists for this puzzle.\n");
    }
    scanf("\n");
    return 0;
}
