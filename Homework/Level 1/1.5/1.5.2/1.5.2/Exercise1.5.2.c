//
//  Exercise1.5.2.c
//  1.5.2
//
//  Created by Andrew Verzino on 6/17/25.
//

#include <stdio.h>

unsigned int factorial(unsigned int n)
{
	if (n == 0 || n == 1)
	{
		return 1U;
	}
	
	return n * factorial(n - 1);
}

int main()
{
	unsigned int n;
	printf("What number to apply factorial: ");
	scanf("%u", &n);
	printf("%u! = %u\n", n, factorial(n));
}
