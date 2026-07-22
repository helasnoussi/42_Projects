#include <stdlib.h>

int	*ft_rrange(int start, int end)
{
	int	*tab;
	int	i;
	int	size;

	i = 0;
	if (start <= end)
		size = end - start + 1;
	else
		size = start - end + 1;
	tab = malloc(sizeof(int) * size);
	if (!tab)
		return (NULL);
	if (start <= end)
	{
		while (end >= start)
		{
			tab[i] = end;
			i++;
			end--;
		}
	}
	else
	{
		while (end <= start)
		{
			tab[i] = end;
			i++;
			end++;
		}
	}
	return (tab);
}
#include <stdio.h>
#include <stdlib.h>

int	*ft_rrange(int start, int end);

void	print_array(int *arr, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		printf("%d", arr[i]);
		if (i < size - 1)
			printf(", ");
		i++;
	}
	printf("\n");
}

int	get_size(int start, int end)
{
	if (start <= end)
		return (end - start + 1);
	else
		return (start - end + 1);
}

int	main(void)
{
	int	*arr;
	int	size;

	// Test 1: (1, 3) → 3, 2, 1
	size = get_size(1, 3);
	arr = ft_rrange(1, 3);
	print_array(arr, size);
	free(arr);

	// Test 2: (-1, 2) → 2, 1, 0, -1
	size = get_size(-1, 2);
	arr = ft_rrange(-1, 2);
	print_array(arr, size);
	free(arr);

	// Test 3: (0, 0) → 0
	size = get_size(0, 0);
	arr = ft_rrange(0, 0);
	print_array(arr, size);
	free(arr);

	// Test 4: (0, -3) → -3, -2, -1, 0
	size = get_size(0, -3);
	arr = ft_rrange(0, -3);
	print_array(arr, size);
	free(arr);

	return (0);
}

