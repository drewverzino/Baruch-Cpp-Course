//
//  Exercise1.3.2.c
//  1.3.2
//
//  Created by Andrew Verzino on 6/16/25.
//

#include <stdio.h>

int main()
{
	double base, height;
	printf("Enter base: ");
	scanf("%lf", &base);
	
	printf("Enter height: ");
	scanf("%lf", &height);

	double area = 0.5 * base * height;
	printf("Area = %.2f\n", area);
	
	return 0;
}
