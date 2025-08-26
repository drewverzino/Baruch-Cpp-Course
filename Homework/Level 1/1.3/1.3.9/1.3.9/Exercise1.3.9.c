//
//  Exercise9.c
//  1.3.9
//
//  Created by Andrew Verzino on 6/17/25.
//

/* Conditional expressions */
#include <stdio.h>
int main()
{
	int x = 1;
	int y = 1;
	int z = 1;
	
	x += y += x;
	/* x = x + y += x = x + (y = y + x) = 1 + (y = 1 + 1) = 1 + (y = 2) = 3 */
	/* x = 3; y = 2 */
	
	printf("%d\n\n", (x < y) ? y : x); // Number 1 -> (3 < 2) ? 2 : 3 = 0 ? 2 : 3 = 3
	printf("%d\n", (x < y) ? x++ : y++); // Number 2 -> (3 < 2) ? 3++ : 2++ = 0 ? 3++ : 2++ = 2++ = 2
	printf("%d\n", x); // Number 3 -> 3
	printf("%d\n", y); // Number 4 -> 3
	
	return 0;
}
