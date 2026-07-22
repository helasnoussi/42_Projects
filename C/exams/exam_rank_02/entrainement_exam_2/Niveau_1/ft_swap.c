#include <stdio.h>

void	ft_swap(int *a, int *b)
{
	int	temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

int	main(void)
{
	int a;
	int b;

	a = 42;
	b = 50;

	ft_swap(&a, &b);
	printf("a = %d, b = %d\n", a, b);
	return (0);
}