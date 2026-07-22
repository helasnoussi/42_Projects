
#include <stdio.h>

unsigned int	gcd(unsigned int a, unsigned int b)
{
	unsigned int	temp;

	while (b != 0)
	{
		temp = b;
		b = a % b;
		a = temp;
	}
	return (a);
}

unsigned int	lcm(unsigned int a, unsigned int b)
{
	if ((int) a <= 0 || (int) b <= 0)
		return (0);
	return ((a / gcd(a, b)) * b);
}

int	main(void)
{
	unsigned int a = 12;
	unsigned int b = 15;
	unsigned int result = lcm(a, b);
	printf("%u\n", result);
	return (0);
}
