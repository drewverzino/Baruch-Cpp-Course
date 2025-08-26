//
//  Macro.c
//  1.6.1
//
//  Created by Andrew Verzino on 6/20/25.
//

#include "Defs.h"

int main(void)
{
	int a, b;

	/* Prompt user for values */
	printf("Input variable a: ");
	scanf("%d", &a);

	printf("Input variable b: ");
	scanf("%d", &b);

	/* Call macros */
	PRINT1(a);
	PRINT2(a, b);

	return 0;
}
