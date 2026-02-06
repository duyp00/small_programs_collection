#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>
#include <stdbool.h>

#define WIDTH 50
#define HEIGHT 25
#define MAX_LENGTH 100

// Define the direction constants
#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3

typedef struct snake {
    int x[MAX_LENGTH]; // The x coordinates of the snake segments
    int y[MAX_LENGTH]; // The y coordinates of the snake segments
    int length; // The current length of the snake
    int direction; // The current direction of the snake
} snake;

typedef struct food {
    int x; // The x coordinate of the food
    int y; // The y coordinate of the food
} food;

snake s;
food f;
int score;
bool game_over;
//bool paused = 1; // for new features

void init() {
    s.length = 2; // The initial length
    s.direction = RIGHT; // The initial direction is right
    // Set the initial positions of the snake segments
    for (int i = 0; i < s.length; i++) {
        s.x[i] = s.length - i - 1;
        s.y[i] = 0;
    }
    // Initialize the food
    srand(time(NULL)); // Set the random seed
    // Generate a random position for the food
    f.x = rand() % WIDTH;
    f.y = rand() % HEIGHT;
    score = 0;
    game_over = 0;
    //paused = 0; // no need because it must be 0 previously to lose
}

// Draw the game board
void draw() {
    // Clear the screen
    system("cls");
    // Print the top border
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n");
    // Print the board
    for (int i = 0; i < HEIGHT; i++) {
        printf("#"); // Print the left border
        for (int j = 0; j < WIDTH; j++) {
            bool printed = 0; // A flag to indicate if a character is printed
            // Check if the current position is the food
            if (i == f.y && j == f.x) {
                printf("x"); // Print the food
                printed = 1;
            }
            // Check if the current position is the snake
            for (int k = 0; k < s.length; k++) {
                if (i == s.y[k] && j == s.x[k]) {
                    if (k != 0) printf("o"); // Print the head of the snake
                    else printf("+"); // Print the body of the snake
                    printed = 1;
                    break;
                }
            }
            // Print blank space between
            if (!printed) printf(" ");
        }
        printf("#\n"); // Print the right border and a new line
    }
    // Print the bottom border
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#");
    }
    printf("\nScore: %d\n", score);

}

// Update the game logic
void update() {
    // Get the user input
    char input = ' ';
    if (kbhit()) { // Check if a key is pressed
        input = getch(); // Get the pressed key
    }
    if (input != 'p') printf("Press P to pause\n");
    else {
        //paused = !paused;
		printf("Press P to resume\n");
		input = getch();
		//if (input == 'p') paused = !paused;
		while (input != 'p') {
			input = getch();
			//if (input == 'p') paused = !paused;
		}
    }
    // Change the direction according to the input
    switch (input) {
        case 'w':
        case 'W':
            if (s.direction != DOWN) {
                s.direction = UP;
            }
            break;
        case 's':
        case 'S':
            if (s.direction != UP) {
                s.direction = DOWN;
            }
            break;
        case 'a':
        case 'A':
            if (s.direction != RIGHT) {
                s.direction = LEFT;
            }
            break;
        case 'd':
        case 'D':
            if (s.direction != LEFT) {
                s.direction = RIGHT;
            }
            break;
    }
    // Move the snake
    // Update the positions of the snake segments from tail to head
    for (int i = s.length - 1; i > 0; i--) {
        s.x[i] = s.x[i - 1];
        s.y[i] = s.y[i - 1];
    }
    // Update the position of the snake head according to the direction
    switch (s.direction) {
        case UP:
            s.y[0]--;
            break;
        case DOWN:
            s.y[0]++;
            break;
        case LEFT:
            s.x[0]--;
            break;
        case RIGHT:
            s.x[0]++;
            break;
    }
    // Check if the snake eats the food
    if (s.x[0] == f.x && s.y[0] == f.y) {
        // Increase the score
        score++;
        // Increase the length of the snake
        s.length++;
        // Generate a new position for the food
        f.x = rand() % WIDTH;
        f.y = rand() % HEIGHT;
    }
    // Check if the snake hits the wall or itself
    if (s.x[0] < 0 || s.x[0] >= WIDTH || s.y[0] < 0 || s.y[0] >= HEIGHT) {
        // The snake hits the wall
        game_over = 1; // Set the game over flag to true
        return;
    }
    for (int i = 1; i < s.length; i++) {
        if (s.x[0] == s.x[i] && s.y[0] == s.y[i]) {
            // The snake hits itself
            game_over = 1; // Set the game over flag to true
            return;
        }
    }
}

void start() {
    init();
    while (!game_over) {
        draw();
        update();
        Sleep(65);
		if (game_over) {
			printf("Game over\nPress R to replay or Q to quit\n");
			char replay;
			replay = getch();
			while (replay != 'r' && replay != 'q') replay = getch();
			if (replay == 'r') init();
		}
	}
}

int main() {
    start();
	return 0;
}
