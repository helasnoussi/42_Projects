#include <stddef.h>

size_t	ft_strcspn(const char *s, const char *reject)
{
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	while (s[i])
	{
		j = 0;
		while (reject[j])
		{
			if (s[i] == reject[j])
				return (i);
			j++;
		}
		i++;
	}
	return (i);
}

#include <stdio.h>

int	main(void)
{
	char	str[] = "hello, world";
	char	reject1[] = "o";
	char	reject2[] = "xyz";

	printf("%zu\n", ft_strcspn(str, reject1));
	printf("%zu\n", ft_strcspn(str, reject2));
	return (0);
}
