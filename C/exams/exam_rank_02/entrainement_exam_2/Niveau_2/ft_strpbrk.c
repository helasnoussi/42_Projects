char *ft_strpbrk(const char *s1, const char *s2)
{
    int i = 0;
    int j;

    while (s1[i]) // Parcourt chaque caractère de s1
    {
        j = 0;
        while (s2[j]) // Parcourt chaque caractère de s2
        {
            if (s1[i] == s2[j]) // Si on trouve un caractère commun
                return (char *)&s1[i]; // On retourne un pointeur vers ce caractère dans s1
            j++;
        }
        i++;
    }
    return (0); // Aucun caractère commun trouvé
}
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    const char *s1 = "bonjour";
    const char *s2 = "aeiou"; // On cherche les voyelles

    char *result = ft_strpbrk(s1, s2);

    if (result)
        printf("Premier caractère trouvé : '%c'\n", *result);
    else
        printf("Aucun caractère trouvé.\n");

    return 0;
}
