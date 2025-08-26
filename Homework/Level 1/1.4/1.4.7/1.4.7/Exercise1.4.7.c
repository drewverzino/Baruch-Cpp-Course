//
//  Exercise1.4.7.c
//  1.4.7
//
//  Created by Andrew Verzino on 6/17/25.
//

#include <stdio.h>
int main()
{
	int threes = 0;
	int c;
	
	while ((c = getchar()) != EOF)
	{
		if (c == '3') threes++;
	}
	
	switch (threes)
	{
		case 0:
			printf("Number three appeared zero times.\n");
			break;
		case 1:
			printf("Number three appeared one times.\n");
			break;
		case 2:
			printf("Number three appeared two times.\n");
			break;
		default:
			printf("The number three appears more than two times.\n");
			break;
	}
	
	return 0;
}
