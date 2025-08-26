//
//  Exercise1.4.2.c
//  1.4.2
//
//  Created by Andrew Verzino on 6/17/25.
//

#include <stdio.h>

int main ()
{
	int c, chars = 0, words = 0, newlines = 0;
	int in_word = 0;
	
	do
	{
		c = getchar();
		if (c == EOF)
		{
			break;
		}
		
		chars++;
		
		if (c == 10)
		{
			newlines++;
		}
		
		if (c == 32 || c == 9 || c == 10)
		{
			in_word = 0;
		}
		else if (!in_word)
		{
			in_word = 1;
			words++;
		}
	}
	while (1);
	
	printf("\nCharacters: %d\nWords: %d\nNewlines: %d\n", chars, words, newlines);
	
	return 0;
}
