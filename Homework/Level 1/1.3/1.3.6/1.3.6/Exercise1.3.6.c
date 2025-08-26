//
//  Exercise1.3.6.c
//  1.3.6
//
//  Created by Andrew Verzino on 6/17/25.
//

#include "stdio.h"
int main ()
{
	int number;
	printf("Enter an integer: ");
	scanf("%d", &number);

	int shifted = number >> 2;

	printf("Original number: %d\n", number);
	printf("Shifted result: %d\n", shifted);
	printf("Shift type: %s\n", number < 0 ? "Arithmetic (1s filled in)" : "Logical (0s filled in)");

	return 0;
}
