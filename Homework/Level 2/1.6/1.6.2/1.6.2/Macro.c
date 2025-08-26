//
//  Macro.c
//  1.6.2
//
//  Created by Andrew Verzino on 6/20/25.
//

#include "Defs.h"

int main(void)
{
	int a, b, c;

	/* Obtain inputs */
	printf("Input variable a: ");
	scanf("%d", &a);

	printf("Input variable b: ");
	scanf("%d", &b);

	printf("Input variable c: ");
	scanf("%d", &c);

	/* Call macros */
	PRINT1(a);			/* just a */
	PRINT1(MAX2(a, b)); /* max of a, b */

	PRINT2(a, b);		   /* echo both */
	PRINT1(MAX3(a, b, c)); /* max of three */

	return 0;
}
