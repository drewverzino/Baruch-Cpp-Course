//
//  Exercise1.7.3.c
//  1.7.3
//
//  Created by Andrew Verzino on 6/20/25.
//

/* Predict what will be printed on the screen */
#include <stdio.h>

#define PRD(a) printf("%d", (a)) // Print decimal
#define NL printf("\n");		 // Print new line

// Create and initialse array
int a[] = {0, 1, 2, 3, 4};

int main(void)
{
	int i;
	int *p;

	for (i = 0; i <= 4; i++) PRD(a[i]); // 1
	NL;
	/*
	 01234\n
	*/

	for (p = &a[0]; p <= &a[4]; p++) PRD(*p); // 2
	NL;
	NL;
	/*
	 01234\n\n
	*/

	for (p = &a[0], i = 0; i <= 4; i++) PRD(p[i]); // 3
	NL;
	/*
	 01234\n
	*/

	for (p = a, i = 0; p + i <= a + 4; p++, i++) PRD(*(p + i)); // 4
	NL;
	NL;
	/*
	 024\n\n
	*/

	for (p = a + 4; p >= a; p--) PRD(*p); // 5
	NL;
	/*
	 43210\n
	*/

	for (p = a + 4, i = 0; i <= 4; i++) PRD(p[-i]); // 6
	NL;
	/*
	 43210\n
	*/

	for (p = a + 4; p >= a; p--) PRD(a[p - a]); // 7
	NL;
	/*
	 43210\n
	*/

	/* Overall Output in Terminal:
	 01234
	 01234

	 01234
	 024

	 43210
	 43210
	 43210
	*/

	return 0;
}
