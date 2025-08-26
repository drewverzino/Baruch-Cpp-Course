//
//  Exercise1.3.7.c
//  1.3.7
//
//  Created by Andrew Verzino on 6/17/25.
//

#include <stdio.h>

int main ()
{
	int number, n;
	
	printf("Please input the number you wish to multiply: ");
	scanf("%d", &number);
	
	printf("Please input the power of 2 (i.e. 2^n): ");
	scanf("%d", &n);
	
	printf("Result: %d\n", number << n);
}
