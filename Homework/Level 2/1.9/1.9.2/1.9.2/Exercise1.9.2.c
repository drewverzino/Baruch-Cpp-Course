//
//  Exercise1.9.2.c
//  1.9.2
//
//  Created by Andrew Verzino on 6/20/25.
//

#include <stdio.h>

#define MAXLINE 100 /* Max chars per line */

/*----------------------------------------------------------------------
 * cleanExit
 * ---------------------------------------------------------------------
 * @fp     : open FILE* (may be NULL)
 * @fname  : file name for final status message
 * @status : 0 = normal exit, non-zero = error / abort
 * Flushes & closes the stream, prints status, and returns to caller.
 *----------------------------------------------------------------------*/
static void clean_exit(FILE *fp, const char *fname, int status)
{
	if (fp != NULL)
	{
		fclose(fp); /* flushes buffer automatically */
	}
	if (status == 0)
	{
		printf("Finished writing to \"%s\".\n", fname);
	}
	else
	{
		printf("Program aborted.\n");
	}
}

int main(void)
{
	char buffer[MAXLINE]; /* temporary storage for each line	*/
	char filename[100];	  /* user-supplied output file name	*/
	int c = 0;			  /* current character from getchar */
	int i = 0;			  /* current length of buffer	 */
	FILE *fp = NULL;	  /* file handle */

	/* Ask for output file name */
	printf("Enter output filename: ");
	if (scanf("%99s", filename) != 1)
	{
		printf("Input error.\n");
		return 1;
	}

	/* Clear trailing newline after scanf */
	while ((c = getchar()) != '\n' && c != EOF)
	{
	}

	/* Open file in text-write mode */
	fp = fopen(filename, "w");
	if (fp == NULL)
	{
		perror("fopen");
		return 1;
	}

	printf("\nType text and press ENTER to save the line.\n");
	printf("Press CTRL + A (^A) **or** CTRL + D (EOF) to exit.\n\n");

	/*======================== main input loop =======================*/
	while (1)
	{
		i = 0;

		/* Read characters until newline, ^A, or EOF */
		while ((c = getchar()) != '\n')
		{
			/* ======= exit conditions ======= */
			if (c == EOF) /* CTRL + D in Unix or CTRL + Z in Windows */
			{
				fprintf(fp, "CTRL + D / EOF is a correct ending.\n");
				clean_exit(fp, filename, 0);
				return 0;
			}

			if (c == 1) /* CTRL + A (ASCII 1) */
			{
				fprintf(fp, "CTRL + A is a correct ending.\n");
				clean_exit(fp, filename, 0);
				return 0;
			}

			/* ======= regular character ======= */
			if (i < MAXLINE - 1) /* Keep room for null byte */
			{
				buffer[i++] = (char)c;
			}
		}

		/* newline reached → terminate string and write to file ------*/
		buffer[i] = '\0';
		/* Write the buffered line and flush immediately */
		fprintf(fp, "%s\n", buffer);
		fflush(fp); /* Force data to disk NOW */
	}

	/* Program never reaches here, but good practice -----------------*/
	clean_exit(fp, filename, 0);
	return 0;
}
