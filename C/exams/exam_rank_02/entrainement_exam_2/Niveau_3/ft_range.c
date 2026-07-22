
//#include <stdio.h>
#include <stdlib.h>

int	*ft_range(int start, int end)
{
	int	*tab;
	int	i;
	int	size;

	if (start <= end)
		size = end - start + 1;
	else
		size = start - end + 1;
	tab = malloc(sizeof(int) * size);
	if (!tab)
		return (NULL);
	i = 0;
	if (start <= end)
	{
		while (start <= end)
		{
			tab[i] = start;
			start++;
			i++;
		}
	}
	else
	{
		while (start >= end)
		{
			tab[i] = start;
			start--;
			i++;
		}
	}
	return (tab);
}
/*
int	main(void)
{
	int	*res;
	int	i;
	int	start;
	int	end;
	int	size;

	//test ascending range
	start = 1;
	end = 3;
	size = (start <= end) ? (end - start + 1) : (start - end + 1);
	res = ft_range(start, end);
	if (!res)
		return (1);
	for (i = 0; i < size; i++)
		printf("%d", res[i]);
	printf("\n");
	free(res);
	//test descending range
	start = 3;
	end = 1;
	size = (start <= end) ? (end - start + 1) : (start - end + 1);
	res = ft_range(start, end);
	if (!res)
		return (1);
	for (i = 0; i < size; i++)
		printf("%d", res[i]);
	printf("\n");
	free(res);
	return (0);
}*/

#include <stdlib.h>
int	*ft_range(int start, int end)
{
	int	i;
	int	*tab;

	i = 0;
	if (start > end)
	{
		tab = malloc(sizeof(int) * (start - end + 1));
		if (!tab)
			return (NULL);
		while (start >= end)
		{
			tab[i] = start;
			start--;
			i++;
		}
	}
	else
	{
		tab = malloc(sizeof(int) * (end - start + 1));
		if (!tab)
			return (NULL);
		while (start <= end)
		{
			tab[i] = start;
			start++;
			i++;
		}
	}
	return (tab);
}

#include <stdio.h>

int	main(void)
{
	int *result;
	int i;

	// Test case 1: (1, 3) should return [1, 2, 3]
	printf("Test 1 - ft_range(1, 3): ");
	result = ft_range(1, 3);
	for (i = 0; i < 3; i++)
		printf("%d ", result[i]);
	printf("\n");
	free(result);
}
