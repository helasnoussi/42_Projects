#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

#define MAX_INPUT_BUFFER_SIZE (10000 + 1)

int ft_strncmp(char *s1, char *s2, int n)
{
    int i = 0;

    while (i < n && s1[i] == s2[i])
        i++;
    if (i == n)
        return (1);
    return (0);
}

int main(int argc, char **argv)
{
/*buffer → stocke tout le texte lu depuis stdin

c → lit un caractère à la fois

ret → valeur de retour de read

i → index de remplissage du buffer

j → index pour parcourir le buffer

len → longueur de la chaîne à remplacer*/
    char    *buffer; //
    char    c;
    int     ret;
    int     i = 0;
    int     j = 0;
    int     len;

    if (argc != 2 || argv[1] == NULL || strlen(argv[1]) == 0)
        return (1);

    buffer = malloc(MAX_INPUT_BUFFER_SIZE);
    if (!buffer)
    {
        perror("Error");
        return (1);
    }

    while ((ret = read(0, &c, 1)) > 0) //Lit 1 caractère à la fois depuis stdin; ret > 0 → un caractère lu
    {
        if (i >= MAX_INPUT_BUFFER_SIZE - 1) // Empêche de dépasser la taille du buffer
            break;
        buffer[i++] = c; //Stocke le caractère dans le buffer; Incrémente i
    }
    buffer[i] = '\0'; // Ajoute le caractère de fin de chaîne

    if (ret == -1)  //Si read a échoué : affiche l’erreur; libère la mémoire; quitte avec 1
    {
        perror("Error");
        free(buffer);
        return (1);
    }

    len = strlen(argv[1]); //Longueur de la chaîne à remplacer
    while (buffer[j]) //Parcourt le texte caractère par caractère
    {
        if (j + len <= i && ft_strncmp(&buffer[j], argv[1], len)) // Vérifie : qu’on ne dépasse pas le buffer; que la chaîne à partir de j correspond à argv[1]
        {
            for (int k = 0; k < len; k++) // Affiche autant de * que la longueur de la chaîne remplacée
                printf("*");
            j += len; // Avance j pour sauter la chaîne remplacée
        }
        else
        {
            printf("%c", buffer[j]); //Sinon : affiche le caractère courant; avance d’un caractère
            j++;
        }
    }
    free(buffer); // Libère la mémoire
    return (0); // Quitte avec succès
}
