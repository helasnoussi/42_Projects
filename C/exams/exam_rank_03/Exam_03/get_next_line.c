#include "get_next_line.h"

char *ft_strdup(char *src)
{
    int i; 
    int len;
    char *dest;

    if (!src)
        return (NULL);
    i = 0;
    len = 0;
    while (src[len])
        len++;
    dest = malloc(sizeof(char) * (len + 1));
    if (!dest)
        return (NULL);
    while (src[i])
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
    return (dest);
}

char	*get_next_line(int fd)
{
	static char	buffer[BUFFER_SIZE];
	static int	buffer_position = 0;
	static int	bytes_read = 0;
	char		line[70000];
	int			line_position;

	line_position = 0;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	while (1)
	{
		if (buffer_position >= bytes_read)
		{
			bytes_read = read(fd, buffer, BUFFER_SIZE);
			buffer_position = 0;
			if (bytes_read == -1) // gestion des erreurs
				return (NULL);
			if (bytes_read == 0) // aucune ligne
			{
				if (line_position == 0) // fin du fichier
					return (NULL);
				else
					break ;
			}
		}
		line[line_position] = buffer[buffer_position];
			// copie le prochain caractere du buffer dans line
		line_position++;
		buffer_position++;                   // avance les 2 positions
		if (line[line_position - 1] == '\n')
			// si le dernier caractere est \n arret la ligne est complete
			break ;
	}
	line[line_position] = '\0'; // termine le ligne par \0
	return (ft_strdup(line));   // retourne une duplication de line
}

int	main(void)
{
	int		fd;
	char	*line;
	int		line_count;

	line_count = 0;
	// Ouvrir un fichier pour le test
	fd = open("test.txt", O_RDONLY);
	if (fd == -1)
	{
		printf("Erreur: impossible d'ouvrir le fichier\n");
		return (1);
	}
	// Lire et afficher les lignes
	while ((line = get_next_line(fd)) != NULL)
	{
		line_count++;
		printf("Ligne %d: %s", line_count, line);
		free(line);
	}
	close(fd);
	return (0);
}
//gcc -D BUFFER_SIZE=10 get_next_line.c -o gnl && ./gnl
