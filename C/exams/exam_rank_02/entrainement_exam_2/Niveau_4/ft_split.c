
#include <stdlib.h>

char *ft_strncpy(char *dest, const char *src, size_t n)
{
    size_t i;

    for (i = 0; i < n && src[i] != '\0'; i++)
        dest[i] = src[i];
    for (; i < n; i++)
        dest[i] = '\0';
    return dest;
}

char **ft_split(char *str)
{
    int i = 0;
    int j = 0;
    int k = 0;
    char **tab;

    tab = malloc(sizeof(char *) * 1000); // tableau de pointeurs
    if (!tab)
        return (0);

    while (str[i])
    {
        while (str[i] && (str[i] == ' ' || str[i] == '\t' || str[i] == '\n'))
            i++;
        j = i;
        while (str[i] && str[i] != ' ' && str[i] != '\t' && str[i] != '\n')
            i++;
        if (i > j)
        {
            tab[k] = malloc(sizeof(char) * ((i - j) + 1));
            if (!tab[k])
                return (0);
            ft_strncpy(tab[k], &str[j], i - j);
            tab[k][i - j] = '\0';
            k++;
        }
    }
    tab[k] = 0;
    return (tab);
}

#include <stdio.h>

int main(void)
{
    char str[] = "Bonjour   le monde\tet\nles   étudiants";
    char **result = ft_split(str);
    int i = 0;

    if (!result)
        return 1;

    while (result[i])
    {
        printf("Mot %d : %s\n", i, result[i]);
        free(result[i]);
        i++;
    }
    free(result);

    return 0;
}

#include <stdio.h>

int	main(void)
{
	char	*s;
	char	**res;

	s = "bonjour les amis";
	res = ft_split(s);
	for (int i = 0; res[i]; i++)
		printf("%s\n", res[i]);
	return (0);
}
