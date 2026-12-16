#include <stdbool.h>
#include <stdio.h>

// size of the sudoku grid
#define N 9

void printGrid(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        if (i > 0 && i % 3 == 0) {
            printf("------+-------+------\n");
        }
        for (int j = 0; j < N; j++) {
            if (j > 0 && j % 3 == 0) {
                printf("| ");
            }
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// check row, column, and 3x3 subgrid in a single pass
bool isSafe(int grid[N][N], int row, int col, int num) {
    int rowStart = row - row % 3;
    int colStart = col - col % 3;

    for (int i = 0; i < N; i++) {
        if (grid[row][i] == num ||
            grid[i][col] == num ||
            grid[rowStart + i / 3][colStart + i % 3] == num) {
            return false;
        }
    }
    return true;
}

// find the next empty cell starting from (*row, *col)
bool findEmptyCell(int grid[N][N], int* row, int* col) {
    for (int r = *row; r < N; r++) {
        int startCol = (r == *row) ? *col : 0;
        for (int c = startCol; c < N; c++) {
            if (grid[r][c] == 0) {
                *row = r;
                *col = c;
                return true;
            }
        }
    }
    return false;
}

// improved: can resume from previous cell during recursion with `row` and `column` param
bool solveSudoku(int grid[N][N], int row, int col) {

    // if there is no empty cell, the puzzle is solved
    if (!findEmptyCell(grid, &row, &col)) {
        return true;
    }

    // try numbers from 1 to 9 in the empty cell
    for (int num = 1; num <= N; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;

            // resume the next empty-cell search from the next cell (next column)
            if (solveSudoku(grid, row, col + 1)) {
                return true;
            }

            // if a branch solution fails, backtrack and undo the number
            grid[row][col] = 0;
        }
    }

    return false;
}

void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void createPuzzle(int grid[N][N]) {
    int row, col, num;
    char choice;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = 0;
        }
    }

    printf("Do you want to fill a cell? (y/n): ");
    if (scanf(" %c", &choice) != 1) {
        return;
    }

    while (choice == 'y' || choice == 'Y') {

        printf("Enter row (1-9), column (1-9), and number (1-9): ");
        if (scanf("%d %d %d", &row, &col, &num) != 3) {
            printf("Invalid input. Please enter three numbers.\n");
            clearInputBuffer();
        } else if (row < 1 || row > 9 || col < 1 || col > 9 || num < 1 || num > 9) {
            printf("Out of range. Values must be between 1 and 9.\n");
        } else {
            int r = row - 1;
            int c = col - 1;

            if (isSafe(grid, r, c, num)) {
                grid[r][c] = num;
            } else {
                printf("Conflict: %d cannot be placed at (%d, %d).\n", num, row, col);
            }
        }

        printf("Do you want to fill another cell? (y/n): ");
        if (scanf(" %c", &choice) != 1) {
            break;
        }
    }
}

int main(void) {
    int grid[N][N];

    createPuzzle(grid);

    printf("\nThe puzzle you entered is:\n");
    printGrid(grid);

    if (solveSudoku(grid, 0, 0)) {
        printf("\nThe solution is:\n");
        printGrid(grid);
    } else {
        printf("\nNo solution exists for this puzzle.\n");
    }

    return 0;
}
