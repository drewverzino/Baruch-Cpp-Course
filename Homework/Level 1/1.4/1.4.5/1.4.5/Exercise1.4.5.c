//
//  Exercise1.4.5.c
//  1.4.5
//
//  Created by Andrew Verzino on 6/17/25.
//

#include <stdio.h>

int main()
{
	int init_temp = 0, end_temp = 19, step_size = 1;
	
	printf("%10s %10s\n", "Fahrenheit", "Celsius");
	for (int cels = init_temp; cels <= end_temp; cels += step_size)
	{
		double fahr = (9.0 / 5.0) * cels + 32;
		printf("%10.1f %10d\n", fahr, cels);
	}
	
	return 0;
}
