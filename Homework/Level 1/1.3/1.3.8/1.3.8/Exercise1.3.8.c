//
//  Exercise1.3.8.c
//  1.3.8
//
//  Created by Andrew Verzino on 6/17/25.
//

/* Assignment operators */
#include <stdio.h>
int main()
{
	int x = 2;
	int y;
	int z;
	
	x *= 3 + 2; // x = 2 * (3 + 2) = 2 * (5) = 10
	printf("x=%d\n", x);
	
	x *= y = z = 4; // x = 10 * (y = z = 4) = 10 * (4) = 40
	printf("x=%d\n", x);
	
	x = y == z; // x = (4 == 4) = 1
	printf("x=%d\n", x);
	
	return 0;
}
