//
//  Exercise1.7.2.c
//  1.7.2
//
//  Created by Andrew Verzino on 6/20/25.
//

/* Calculate the length of a string */
#include <stdio.h>
#define MAXLINE 30

// String length declaration
int Length(char str[]);

int main(void)
{
	char string[MAXLINE + 1]; // Line of maxium 30 chars + \0
	int c;					  // The input character
	int i = 0;				  // The counter

	// Print intro text
	printf("Type up to %d chars. Exit with ^Z\n", MAXLINE);

	// Get the characters
	while ((c = getchar()) != EOF && i < MAXLINE)
	{
		// Append entered character to string
		string[i++] = (char)c;
	}

	string[i] = '\0'; // String must be closed with \0
	printf("String length is %d\n", Length(string));

	return 0;
}

/* Implement the Length() function here */
/*----------------------------------------------------------------------
 * int Length(char str[])
 * Counts characters until the first '\0'.
 *----------------------------------------------------------------------*/
int Length(char str[])
{
	int len = 0;
	/* Iterate through string */
	while (str[len] != '\0')
	{
		/* Every non null-terminating char increments len by 1 */
		len++;
	}
	return len;
}
