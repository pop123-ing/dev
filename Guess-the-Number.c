#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define difficulty levels
typedef enum {
    EASY, MEDIUM, HARD
} DifficultyLevel;

// Player information structure
typedef struct {
    int score;
    int maxAttempts;
    int highScore;
} PlayerInfo;

// Initialize game parameters
void initGame(PlayerInfo *info, DifficultyLevel level) {
    info->score = 0;
    info->maxAttempts = (level == EASY ? 10 : (level == MEDIUM ? 8 : 5));
    info->highScore = 0;
}

// Generate a random number
int generateSecretNumber(DifficultyLevel level) {
    int range;
    switch (level) {
        case EASY:
            range = 100;
            break;
        case MEDIUM:
            range = 500;
            break;
        case HARD:
            range = 1000;
            break;
        default:
            range = 100;
    }
    return rand() % range + 1;
}

// Display game menu
void displayMenu() {
    printf("===================================\n");
    printf("           Number Guessing Game\n");
    printf("===================================\n");
    printf("1. Easy mode (1-100, 10 attempts)\n");
    printf("2. Medium mode (1-500, 8 attempts)\n");
    printf("3. Hard mode (1-1000, 5 attempts)\n");
    printf("4. Exit game\n");
    printf("===================================\n");
}

// Display game hint
void displayHint(int guess, int secretNumber) {
    if (guess < secretNumber) {
        printf("Too small!\n");
    } else if (guess > secretNumber) {
        printf("Too big!\n");
    } else {
        printf("Congratulations! You guessed the number!\n");
    }
}

// Display game over message
void displayGameOver(int attempts, int secretNumber, int score) {
    printf("\n-----------------------------------\n");
    if (score > 0) {
        printf("🎉 Congratulations! You guessed the number in %d attempt(s)!\n", attempts);
    } else {
        printf("💔 Sorry, you didn't guess it in %d attempts. The correct answer was %d.\n", attempts, secretNumber);
    }
}

// Display game score
void displayScore(int score, int highScore) {
    if (score > 0) {
        printf("Your score: %.2f seconds\n", score);
    } else {
        printf("You guessed the number in %d attempt(s).\n", score);
    }
}

// Main game loop
int playGame(PlayerInfo *info, DifficultyLevel level) {
    int secretNumber = generateSecretNumber(level);
    int guess = 0;
    int attempts = 0;
    clock_t start = clock();

    printf("Welcome to the Number Guessing Game!\n");
    printf("I have thought of a number between %d and %d. You have %d attempts.\n", 1, level == EASY ? 100 : (level == MEDIUM ? 500 : 1000), info->maxAttempts);

    while (attempts < info->maxAttempts) {
        printf("Enter your guess: ");
        scanf("%d", &guess);
        attempts++;

        if (guess == secretNumber) {
            clock_t end = clock();
            double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
            displayScore(elapsed, 0);
            return attempts;
        } else {
            displayHint(guess, secretNumber);
        }

        // If it's the last attempt, prompt
        if (attempts == info->maxAttempts) {
            printf("Last attempt!\n");
        }
    }

    clock_t end = clock();
    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    displayScore(elapsed, 0);
    return -1; // Failed
}

// Main game loop
int main() {
    DifficultyLevel level = EASY;
    int choice;

    while (1) {
        displayMenu();
        printf("Select mode (1-3) or exit (4): ");
        scanf("%d", &choice);

        if (choice == 4) {
            break;
        }

        switch (choice) {
            case 1:
                level = EASY;
                break;
            case 2:
                level = MEDIUM;
                break;
            case 3:
                level = HARD;
                break;
            default:
                printf("Invalid choice. Please select again.\n");
                continue;
        }

        PlayerInfo info = {0};
        initGame(&info, level);
        int result = playGame(&info, level);

        if (result > 0) {
            info.highScore = (info.highScore < result) ? result : info.highScore;
            printf("Your highest score is: %d attempts\n", info.highScore);
        } else {
            printf("Game over. Your score is: %d attempts.\n", info.score);
        }

        // Ask if continue
        int continueGame;
        printf("Continue game? (1 - yes, 2 - no): ");
        scanf("%d", &continueGame);
        if (continueGame != 1) {
            break;
        }
    }

    return 0;
}
