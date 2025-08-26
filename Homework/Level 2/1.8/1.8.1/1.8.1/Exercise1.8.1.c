//
//  Exercise1.8.1.c
//  1.8.1
//
//  Created by Andrew Verzino on 6/20/25.
//

#include <stdio.h>

/*----------------------------------------------------------------------
 * Struct: Article
 * Represents an inventory article with
 *   • article_number – unique ID
 *   • quantity       – units in stock
 *   • description    – up to 19 visible chars (+ '\0')
 *----------------------------------------------------------------------*/
typedef struct Article
{
	int article_number;
	int quantity;
	char description[20];
} Article;

/*----------------------------------------------------------------------
 * void Print(const Article* p)
 * @p : pointer to an Article to display
 * Prints each field in a human-readable format.
 *----------------------------------------------------------------------*/
void Print(Article *p);

int main(void)
{
	/* Initialize Article struct */
	Article item = {1000, 10, "This is a test"};
	Print(&item); /* display the article */
	return 0;
}

void Print(Article *p)
{
	/* Print out Article members */
	printf("Article number: %d\n", p->article_number);
	printf("Article quantity: %d\n", p->quantity);
	printf("Article description: %s\n", p->description);
}
