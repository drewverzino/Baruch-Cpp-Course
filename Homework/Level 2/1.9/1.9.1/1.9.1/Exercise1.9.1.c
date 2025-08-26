//
//  Exercise1.9.1.c
//  1.9.1
//
//  Created by Andrew Verzino on 6/20/25.
//

#include <stdio.h>

#define MAXLINE 100

int main(void)
{
	char buff[MAXLINE]; /* holds the current line */
	int i = 0;			/* current length of buffer */
	int c = 0;			/* character just read */

	printf("Enter text. Press ENTER to display.\n");
	printf("Press CTRL + A to exit.\n\n");

	while (1)
	{
		i = 0; /* start fresh for each line */

		/* Read characters until newline, ^A, or EOF */
		while ((c = getchar()) != '\n')
		{
			if (c == EOF) /* CTRL + D in Unix or CTRL + Z in Windows */
			{
				printf("CTRL + D / EOF is a correct ending.\n");
				return 0;
			}

			if (c == 1) /* CTRL-A (ASCII 1) */
			{
				printf("CTRL + A is a correct ending.\n");
				return 0;
			}

			if (i < MAXLINE - 1) /* Keep room for null byte */
			{
				buff[i++] = (char)c; /* cast read character as char instead of int */
			}
		}
		buff[i] = '\0'; /* null-terminate the string */
		printf("You entered: %s\n", buff);
	}

	/* Should never reach here */
	return 0;
}
