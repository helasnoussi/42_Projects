#include <unistd.h>

int ft_strlen(char *s)
{
    int i = 0;

    while(s[i])
        i++;
    return i;
}

void    ft_putstr(char *s)
{
    write(1, s, ft_strlen(s));
    write(1, "\n", 1);
}

void    swap(char *a, char *b)
{
    char tmp = *a;
    *a = *b;
    *b = tmp;
}

void    ft_sort(char *s)
{
    int i = 0;
    int j;
    while (s[i])
    {
        j = i + 1;
        while (s[j])
        {
            if (s[i] > s[j])
                swap(&s[i], &s[j]);
            j++;
        }
        i++;
    }
}

void    backtrack(char *s, int l, int r)
{
    if (l == r)
    {
        ft_putstr(s);
        return;
    }
    for (int i = l; i <= r; i++)
    {
        swap(&s[i], &s[l]);
        backtrack(s, l + 1, r);
        swap(&s[i], &s[l]);
    }
}

int main(int argc, char **argv)
{
    if (argc < 2)
        return 1;
    char *s = argv[1];
    int r = ft_strlen(s);
    ft_sort(s);
    backtrack(s, 0 , r-1);
    return 0;
}


