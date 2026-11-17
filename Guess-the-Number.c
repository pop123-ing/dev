#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum { MIN_NUMBER = 1, MAX_NUMBER = 100 };

static int read_int(const char *prompt, int min, int max, int *value)
{
	char line[128];

	for (;;) {
		char *end;
		long parsed;

		fputs(prompt, stdout);
		fflush(stdout);

		if (fgets(line, sizeof line, stdin) == NULL) {
			return 0; /* End-of-file or input error */
		}

		/* Reject an overlong line rather than parsing a partial value. */
		char *newline = NULL;
		for (char *p = line; *p != '\0'; ++p) {
			if (*p == '\n') {
				newline = p;
				break;
			}
		}

		if (newline == NULL && !feof(stdin)) {
			int ch;
			while ((ch = getchar()) != '\n' && ch != EOF) {
				/* Discard the rest of the line. */
			}
			puts("Input is too long. Please try again.");
			continue;
		}

		errno = 0;
		parsed = strtol(line, &end, 10);

		if (end == line || errno == ERANGE) {
			puts("Please enter a whole number.");
			continue;
		}

		while (isspace((unsigned char)*end)) {
			++end;
		}

		if (*end != '\0') {
			puts("Please enter only a whole number.");
			continue;
		}

		if (parsed < min || parsed > max) {
			printf("Please enter a number from %d to %d.\n", min, max);
			continue;
		}

		*value = (int)parsed;
		return 1;
	}
}

static unsigned long long play_round(void)
{
	int answer = rand() % (MAX_NUMBER - MIN_NUMBER + 1) + MIN_NUMBER;
	int guess;
	unsigned long long attempts = 0;
	const char *prompt = "Take a guess (1-100): ";

	for (;;) {
		if (!read_int(prompt, MIN_NUMBER, MAX_NUMBER, &guess)) {
			return 0;
		}

		++attempts;

		if (guess < answer) {
			puts("Too low!");
		} else if (guess > answer) {
			puts("Too high!");
		} else {
			unsigned long long score =
				attempts >= 11 ? 0 : 1000 - (attempts - 1) * 100;

			printf("You got it in %llu guess%s! You earned %llu points.\n",
			       attempts, attempts == 1 ? "" : "es", score);
			return score;
		}

		prompt = "Try again: ";
	}
}

int main(void)
{
	int play_again = 1;
	unsigned long long total_score = 0;

	srand((unsigned int)time(NULL));

	puts("=== Guess the Number ===");
	printf("I'm thinking of a number from %d to %d.\n",
	       MIN_NUMBER, MAX_NUMBER);

	while (play_again) {
		unsigned long long round_score = play_round();

		/* A zero score can be a valid completed round, so check for EOF
		   separately by asking whether input is still available. */
		if (feof(stdin)) {
			break;
		}

		total_score += round_score;
		printf("Total score: %llu\n", total_score);

		if (!read_int("Play again? (1 = yes, 0 = no): ",
			      0, 1, &play_again)) {
			break;
		}
	}

	printf("\nFinal score: %llu\nThanks for playing!\n", total_score);
	return 0;
}