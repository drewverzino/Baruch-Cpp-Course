//
//  Exercise1.5.1.c
//  1.5.1
//
//  Created by Andrew Verzino on 6/17/25.
//

#include "stdio.h"

int minus(int a, int b)
{
	return a - b;
}

int main()
{
	int a, b;
	
	printf("Input the first number to subtract from: ");
	scanf("%d", &a);
	
	printf("Input the second number to subtract by: ");
	scanf("%d", &b);
	
	printf("The result is %d.\n", minus(a, b));
}
