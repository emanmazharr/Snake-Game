#include <iostream>  // For input/output operations
#include <conio.h>   // For keyboard input (_kbhit and _getch functions)
#include <windows.h> // For console manipulation (SetConsoleTextAttribute, SetConsoleCursorPosition)
#include <cstdlib>   // For rand() ,(C++ Standard Library)
using namespace std;
// Define the SnakeGame class
class SnakeGame {
private:
    bool gameOver;                 // Flag to determine if the game is over
    int width;               // Width of the game board
    int height;              // Height of the game board
    int x, y;                      // Current position of the snake's head
    int fruitX, fruitY;            // Position of the fruit
    int score;                     // Player's score
    int tailX[100], tailY[100];    // Arrays to store the snake's tail positions
    int nTail;                     // Number of tail segments
    enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN }; // Enum for snake's movement direction
    Direction dir;                 // Current direction of the snake's movement
    HANDLE hConsole;               // Handle to the console window for text and cursor control
    // Function to set the console text color
    void SetColor(int color) {
        SetConsoleTextAttribute(hConsole, color);
    }
    // Function to move the console cursor to a specific (x, y) position
    void GotoXY(int x, int y) {
        COORD coord = { (int)x, (int)y }; // Create a coordinate object
        SetConsoleCursorPosition(hConsole, coord); // Set the cursor to the given position
    }
    // Function to draw the game board
    void Draw() {
    GotoXY(0, 0);               // Reset cursor to the top-left corner
    SetColor(13);               // Set text color to purple for the border
        // Draw the top border
    for (int i = 0; i < width +2; i++) cout << "#";
      cout << endl;
      // Draw the game area
    for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
    if (j == 0) cout << "#"; // Left wall
    // Draw the snake's head with dynamic color based on the length
    if (i == y && j == x) {
    SetColor(10 + (nTail % 6));  // Color changes based on tail length
     cout << "O";
    SetColor(13); // Reset to purple
    }
   // Draw the fruit
    else if (i == fruitY && j == fruitX) {
    SetColor(12);  // Red color for the fruit
    cout << "F";
    SetColor(13); // Reset to purple
    }
    // Draw the snake's tail
    else {
    bool printTail = false; // Flag to check if a tail segment is here
    for (int k = 0; k < nTail; k++) {
    if (tailX[k] == j && tailY[k] == i) {
    SetColor(14);  // Yellow color for the tail
    cout << "o";
    SetColor(11); // Reset to aqua,disco effect
    printTail = true;
   }
   }
   if (!printTail) cout << " "; // Empty space if no tail 
   }
    if (j == width - 1) cout << "#"; // Right wall,index
   }
   cout << endl;
    }
     // Draw the bottom border
    for (int i = 0; i < width + 2; i++) 
	cout << "#";
    cout << endl;
    // Display the score
        cout << "Score: " << score << endl;
    }
    // Function to handle user input
    void Input() {
    if (_kbhit()) {              // Check if a key is pressed
    switch (_getch()) {      // Get the key and update direction
    case 'a': dir = LEFT; break;  // Move left
    case 'd': dir = RIGHT; break; // Move right
    case 'w': dir = UP; break;    // Move up
    case 's': dir = DOWN; break;  // Move down
    case 'x': gameOver = true; 
	break; // Exit game
    }
    }
    }
    // Function to update the game logic
    void Logic() {
    // Store the previous position of the head
   int prevX = tailX[0], prevY = tailY[0];
   int prev2X, prev2Y;
    // Update the tail to follow the head
    tailX[0] = x;
    tailY[0] = y;
   // Loop through all tail segments, starting from the second segment (i = 1)
  // The first segment (i = 0) is the snake's head
for (int i = 1; i < nTail; i++) {
    
    // Store the current position of the tail segment i in temporary variables
    prev2X = tailX[i];  // Store the X position of the current tail segment
    prev2Y = tailY[i];  // Store the Y position of the current tail segment
    
    // Move the current tail segment to the position of the previous segment
    // This makes the segment follow the one ahead of it
    tailX[i] = prevX;  // Update the X position of segment i to where the previous segment was
    tailY[i] = prevY;  // Update the Y position of segment i to where the previous segment was
    
    // Update prevX and prevY for the next iteration of the loop
    // prevX and prevY store the position of the previous segment in the next loop iteration
    prevX = prev2X;  // Move prevX to the position of the current tail segment
    prevY = prev2Y;  // Move prevY to the position of the current tail segment
}
   // Update the snake's head position based on direction
    switch (dir) {
    case LEFT: x--; break;
    case RIGHT: x++; break;
    case UP: y--; break;
    case DOWN: y++; break;
    default: break;
    }
    // Check for collision with walls
   if (x < 0 || x >= width || y < 0 || y >= height) {
    gameOver = true; // End the game if the snake hits the wall
   }
   // Check for collision with the tail
    for (int i = 0; i < nTail; i++) {
            if (tailX[i] == x && tailY[i] == y)//checking if the snake's head (x, y) collides with any of the tail segments
			 {
    gameOver = true; // End the game if the snake collides with itself
    }
   }
    // Check if the snake eats the fruit
    if (x == fruitX && y == fruitY) {
    score += 10;                 // Increase score
    fruitX = rand() % width;     // Generate new fruit position
    fruitY = rand() % height;    // Generate new fruit position
    nTail++;                     // Increase the tail size
	 // Display a random funny message when fruit is eaten
    string funnyMessages[] = {"Mmm, that fruit was juicy!","Juice Pilado Musambi ka",
    "Nom nom, delicious!",
    "I’m getting hungry for more!",
    "The snake is fed... for now.",
    "Yum! Fruit frenzy!"
    };
    cout << funnyMessages[rand() % 6] << endl;
    }
    }
public:
    // Constructor to initialize the game
    SnakeGame(int w, int h) : width(w), height(h) {
        gameOver = false;         // Initialize the game as not over
        dir = STOP;               // Start with no movement
        x = width / 2;            // Start the snake in the middle of the board
        y = height / 2;
        fruitX = rand() % width;  // Random fruit position
        fruitY = rand() % height;
        score = 0;                // Initial score
        nTail = 0;                // Initial tail length
        hConsole = GetStdHandle(STD_OUTPUT_HANDLE); // Get console handle
    }
    // Function to start the game loop
    void Run() {
    while (!gameOver) {       // Run until the game ends
    Draw();               // Draw the game
    Input();              // Get user input
    Logic();              // Update the game logic
    Sleep(150);           // Pause for a short duration (controls speed)
    }
    // Display a random funny game over message
    string funnyEndings[] = {
    "Oops, you hit the wall!",
    "Game over, try not to slither into walls!",
    "Snake got tired and curled up!",
    "That’s it! Too many apples.",
    "The snake got lost. RIP!","Moye Moye"
     };
    cout << funnyEndings[rand() % 5] << endl;
    }
    };
// Main function to start the game
int main() {
    SnakeGame game(30, 20); // Create a 30x20 game board
    game.Run();             // Start the game loop
    return 0;               // Exit the program
}
