//
// freq.c (Exercise1.4.6)
//  1.4.6
//
//  Created by Andrew Verzino on 6/17/25.
//

#include "stdio.h"

int main()
{
	int zeros = 0, ones = 0, twos = 0, threes = 0, fours = 0, others = 0;
	int c;
	
	while ((c = getchar()) != EOF)
	{
		switch (c)
		{
			case '0':
				zeros++;
				break;
			case '1':
				ones++;
				break;
			case '2':
				twos++;
				break;
			case '3':
				threes++;
				break;
			case '4':
				fours++;
				break;
			default:
				others++;
				break;
		}
	}
	
	printf("\nNumber %d appeared %d times.\n", 0, zeros);
	printf("Number %d appeared %d times.\n", 1, ones);
	printf("Number %d appeared %d times.\n", 2, twos);
	printf("Number %d appeared %d times.\n", 3, threes);
	printf("Number %d appeared %d times.\n", 4, fours);
	printf("All other characters appeared %d times.\n", others);
	
	return 0;
}
