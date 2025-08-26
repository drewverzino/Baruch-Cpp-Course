//
//  Exercise1.4.3.c
//  1.4.3
//
//  Created by Andrew Verzino on 6/17/25.
//

#include <stdio.h>
int main ()
{
	int c, chars = 0, words = 0, newlines = 0;
	int in_word = 0;
	
	while ((c = getchar() != EOF))
	{
		chars++;
		switch (c)
		{
			case 10:
				newlines++;
			case 32:
			case 9:
				in_word = 0;
				break;
			default:
				if (!in_word)
				{
					in_word = 1;
					words++;
				}
				break;
		}
	}
	
	printf("\nCharacters: %d\nWords: %d\nNewlines: %d\n", chars, words, newlines);
	
	return 0;
}

