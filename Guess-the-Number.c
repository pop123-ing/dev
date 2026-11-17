#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
	int play_again = 1;

	srand((unsigned int)time(NULL));
	puts("=== Guess the Number ===");
	puts("I'm thinking of a number from 1 to 100.");

	while (play_again) {
		int answer = rand() % 100 + 1;
		int guess;
		int attempts = 0;

		puts("\nTake a guess:");
		for (;;) {
			if (scanf("%d", &guess) != 1) {
				puts("Please enter a whole number.");
				return 0;
			}

			++attempts;
			if (guess < answer) {
				puts("Too low! Try again:");
			} else if (guess > answer) {
				puts("Too high! Try again:");
			} else {
				printf("You got it in %d guess%s!\n", attempts,
					   attempts == 1 ? "" : "es");
				break;
			}
		}

		puts("Play again? (1 = yes, 0 = no)");
		if (scanf("%d", &play_again) != 1) {
			break;
		}
		play_again = play_again != 0;
	}

	puts("Thanks for playing!");
	return 0;
}
