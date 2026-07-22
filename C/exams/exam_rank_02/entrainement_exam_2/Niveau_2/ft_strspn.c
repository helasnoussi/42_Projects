
#include <stdlib.h>

size_t	ft_strspn(const char *s, const char *accept)
{
	size_t	i;
	size_t	j;
	int		found;

	i = 0;
	while (s[i])
	{
		j = 0;
		found = 0;
		while (accept[j])
		{
			if (s[i] == accept[j])
				found = 1;
			j++;
		}
		if (found == 0)
			return (i);
		i++;
	}
	return (i);
}

#include <stdio.h>

int	main(void)
{
	char		*s;
	const char	*accept = "jfkhpell";

	s = "hello";
	printf("%zu\n", ft_strspn(s, accept));
	return (0);
}
