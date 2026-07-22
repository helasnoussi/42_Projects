#include <unistd.h>

int	appeared_before(char *str, char c, int pos)
{
    int i;

    i = 0;
    while (i < pos)
    {
        if (str[i] == c)
            return (1);
        i++;
    }
    return (0);
}

int main(int argc, char **argv)
{
    int i = 0;
    int j = 0;


    if (argc == 3)
    {
        while (argv[1][i])
        {
            j = 0;
            while (argv[2][j])
            {
                if (argv[1][i] == argv[2][j])
                {
                    if (!appeared_before(argv[1], argv[1][i], i))
                    {
                        write(1, &argv[1][i], 1);
                        break ;
                    }                   
                }
                j++;
            }
            i++;         
        } 
       
    }
    write(1, "\n", 1);
    return (0);
}
