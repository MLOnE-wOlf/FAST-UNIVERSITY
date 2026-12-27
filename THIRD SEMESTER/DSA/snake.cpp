
#include <iostream>
#include <list>
#include <cstdlib>
#include <ctime>
#include <unistd.h>
#include <termios.h>
#include <sys/select.h>

using namespace std;

const int WIDTH = 30;
const int HEIGHT = 15;

struct Point {
    int x, y;
};

list<Point> snake;

Point food;
char direction = 'd';

int score = 0;
bool gameOver = false;

// Terminal input setup
struct Terminal {
    termios oldSettings;

    Terminal() {
        tcgetattr(STDIN_FILENO, &oldSettings);

        termios newSettings = oldSettings;
        newSettings.c_lflag &= ~(ICANON | ECHO);

        tcsetattr(STDIN_FILENO, TCSANOW, &newSettings);
    }

    ~Terminal() {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);
    }
};

// Check whether a key is pressed
char getInput() {
    fd_set set;
    FD_ZERO(&set);
    FD_SET(STDIN_FILENO, &set);

    timeval timeout = {0, 0};

    if (select(STDIN_FILENO + 1, &set, NULL, NULL, &timeout) > 0) {
        char key;
        read(STDIN_FILENO, &key, 1);
        return key;
    }

    return '\0';
}

// Generate food at a random position
void generateFood() {
    bool valid;

    do {
        valid = true;

        food.x = rand() % WIDTH;
        food.y = rand() % HEIGHT;

        for (const Point &p : snake) {
            if (p.x == food.x && p.y == food.y) {
                valid = false;
                break;
            }
        }

    } while (!valid);
}

// Display the game board
void drawGame() {
    cout << "\033[2J\033[H";

    cout << "========== SNAKE GAME ==========\n";
    cout << "Score: " << score << endl;
    cout << "Controls: W A S D | Q = Quit\n\n";

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {

            if (x == 0 || x == WIDTH - 1 ||
                y == 0 || y == HEIGHT - 1) {
                cout << "#";
            }
            else if (x == snake.front().x &&
                     y == snake.front().y) {
                cout << "O";
            }
            else if (x == food.x && y == food.y) {
                cout << "*";
            }
            else {
                bool body = false;

                for (const Point &p : snake) {
                    if (p.x == x && p.y == y) {
                        body = true;
                        break;
                    }
                }

                cout << (body ? "o" : " ");
            }
        }

        cout << endl;
    }

    cout.flush();
}

// Check whether the snake hits itself
bool hitSelf(Point head) {
    for (const Point &p : snake) {
        if (p.x == head.x && p.y == head.y) {
            return true;
        }
    }

    return false;
}

// Move the snake
void moveSnake() {
    Point head = snake.front();

    switch (direction) {
        case 'w': head.y--; break;
        case 's': head.y++; break;
        case 'a': head.x--; break;
        case 'd': head.x++; break;
    }

    // Wall collision
    if (head.x <= 0 || head.x >= WIDTH - 1 ||
        head.y <= 0 || head.y >= HEIGHT - 1) {
        gameOver = true;
        return;
    }

    // Self collision
    if (hitSelf(head)) {
        gameOver = true;
        return;
    }

    // Add new head
    snake.push_front(head);

    // Eat food
    if (head.x == food.x && head.y == food.y) {
        score += 10;
        generateFood();
    }
    else {
        // Remove tail if no food was eaten
        snake.pop_back();
    }
}

int main() {
    srand(time(0));

    Terminal terminal;

    // Initial snake position
    snake.push_back({10, 7});
    snake.push_back({9, 7});
    snake.push_back({8, 7});

    generateFood();

    cout << "Starting Snake Game...\n";
    usleep(1000000);

    while (!gameOver) {

        char key = getInput();

        // Change direction
        if (key == 'w' && direction != 's')
            direction = 'w';

        else if (key == 's' && direction != 'w')
            direction = 's';

        else if (key == 'a' && direction != 'd')
            direction = 'a';

        else if (key == 'd' && direction != 'a')
            direction = 'd';

        else if (key == 'q')
            break;

        moveSnake();

        if (!gameOver)
            drawGame();

        usleep(120000);
    }

    cout << "\n\n========== GAME OVER ==========\n";
    cout << "Final Score: " << score << endl;
    cout << "Thanks for playing!\n";

    return 0;
}
