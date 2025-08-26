//
//  Exercise1.4.4.c
//  1.4.4
//
//  Created by Andrew Verzino on 6/17/25.
//

#include <stdio.h>

int main()
{
	int init_temp = 0, end_temp = 300, step_size = 20;
	
	printf("%10s %10s\n", "Fahrenheit", "Celsius");
	
	for (int fahr = init_temp; fahr <= end_temp; fahr += step_size)
	{
		double cels = (5.0 / 9.0) * fahr - 32;
		printf("%10d %10.1f\n", fahr, cels);
	}
	
	return 0;
}
