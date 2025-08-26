//
//  Exercise1.5.4.c
//  1.5.4
//
//  Created by Andrew Verzino on 6/17/25.
//

#include <stdio.h>

void printnumber(int n)
{
	if (n < 0)
	{
		putchar('-');
		n = -n;
	}
	
	if (n >= 10)
	{
		printnumber(n / 10);
		
	}
	putchar((n % 10) + '0');
}

int main()
{
	int number;
	
	printf("Input a number: ");
	scanf("%d", &number);
	
	printnumber(number);
	putchar('\n');
	
	return 0;
}
