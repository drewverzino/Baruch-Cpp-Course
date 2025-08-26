//
//  Exercise1.7.1.c
//  1.7.1
//
//  Created by Andrew Verzino on 6/20/25.
//

#include <stdio.h>

/*----------------------------------------------------------------------
 * void Swap(int* i, int* j)
 * @i, @j : pointers to two integers to be exchanged.
 *----------------------------------------------------------------------*/
void Swap(int *i, int *j)
{
	int tmp = *j; /* store j’s value temporarily */
	*j = *i;	  /* move i’s value into j */
	*i = tmp;	  /* copy tmp (old j) into i */
}

int main(void)
{
	int i = 123;
	int j = 456;

	printf("BEFORE SWAP: i = %d, j = %d\n", i, j);

	Swap(&i, &j); /* call with pointers */

	printf("AFTER SWAP: i = %d, j = %d\n", i, j);

	return 0;
}
