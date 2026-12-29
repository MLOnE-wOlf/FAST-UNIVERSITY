
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    srand(time(0));

    int choice, number, guess;
    int attempts, score;
    char playAgain;

    cout << "==============================\n";
    cout << "     NUMBER GUESSING GAME\n";
    cout << "==============================\n";

    do {
        cout << "\nSelect Difficulty:\n";
        cout << "1. Easy (1-50, 10 attempts)\n";
        cout << "2. Medium (1-100, 7 attempts)\n";
        cout << "3. Hard (1-200, 5 attempts)\n";
        cout << "Enter choice: ";
        cin >> choice;

        int maxNumber;

        switch (choice) {
            case 1:
                maxNumber = 50;
                attempts = 10;
                break;

            case 2:
                maxNumber = 100;
                attempts = 7;
                break;

            case 3:
                maxNumber = 200;
                attempts = 5;
                break;

            default:
                cout << "Invalid choice!\n";
                continue;
        }

        number = rand() % maxNumber + 1;
        score = 100;

        cout << "\nI have selected a number between 1 and "
             << maxNumber << ".\n";

        bool won = false;

        for (int i = 1; i <= attempts; i++) {
            cout << "\nAttempt " << i << "/" << attempts;
            cout << "\nEnter your guess: ";
            cin >> guess;

            if (guess == number) {
                cout << "\nCongratulations! You guessed it!\n";
                score -= (i - 1) * 10;
                cout << "Your score: " << score << "\n";
                won = true;
                break;
            }
            else if (guess < number) {
                cout << "Too Low! Try a higher number.\n";
            }
            else {
                cout << "Too High! Try a lower number.\n";
            }
        }

        if (!won) {
            cout << "\nGame Over!\n";
            cout << "The correct number was: " << number << "\n";
            cout << "Your score: 0\n";
        }

        cout << "\nPlay Again? (Y/N): ";
        cin >> playAgain;

    } while (playAgain == 'Y' || playAgain == 'y');

    cout << "\nThanks for playing!\n";

    return 0;
}
