//
//  Exercise1.3.3.c
//  1.3.3
//
//  Created by Andrew Verzino on 6/17/25.
//

/* Operators */
#include <stdio.h>

int main()
{
	int x;
	
	x = -3 + 4 * 5 - 6; // x = -3 + 20 - 6 = 11
	printf("x=%d\n", x);
	
	x = 3 + 4 % 5 - 6; // x = 3 + 4 - 6 = 1
	printf("x=%d\n", x);
	
	x = -3 * 4 % -6 / 5 ; // x = (-12 % -6) / 5 = 0 / 5 = 0
	printf("x=%d\n", x);
	
	x = (7 + 6) % 5 / 2; // x = (13 % 5) / 2 = 3 / 2 = 1
	printf("x=%d\n", x);
	
	return 0;
}
