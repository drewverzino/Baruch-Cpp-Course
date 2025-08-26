//
//  Main.c
//  1.5.3
//
//  Created by Andrew Verzino on 6/17/25.
//

#include <stdio.h>
#include "Print.h"

extern void print(int i);

int main()
{
	int i;
	
	printf("Input a value of i: ");
	scanf("%d", &i);
	
	print(i);
	
	return 0;
}
