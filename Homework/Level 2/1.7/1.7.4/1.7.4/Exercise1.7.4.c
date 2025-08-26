//
//  Exercise1.7.4.c
//  1.7.4
//
//  Created by Andrew Verzino on 6/20/25.
//

#include <stdio.h>

/* Forward declaration */
void DayName(unsigned int i);

int main(void)
{
	unsigned int i; /* Store input day as i */

	/* Obtain input i */
	printf("Input which day it is (1-7): ");
	scanf("%u", &i);
	
	/* Print out day based on input */
	DayName(i);

	return 0;
}

/*----------------------------------------------------------------------
 * void DayName(unsigned int day)
 * Prints "Day n is a <weekday>".
 *----------------------------------------------------------------------*/
void DayName(unsigned int i)
{
	/* Check boundary conditions */
	if (i == 0 || i > 7)
	{
		printf("Invalid day number. Must be within the range (1-7).\n");
	}
	else
	{
		const char *Days[7] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
		printf("Day %d is a %s\n", i, Days[i - 1]);
	}
}
