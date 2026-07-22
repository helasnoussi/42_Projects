

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int is_safe(int *positions, int colonne_actuelle, int ligne_actuelle)
{
    //verifie si 1 reine peut etre placee a la ligne: ligne_actuelle et colonne: colonne actuelle  
    for (int i = 0; i < colonne_actuelle; i++)
    {
        int ligne_precedente = positions[i];
        if (ligne_precedente == ligne_actuelle || ligne_precedente + i == ligne_actuelle + colonne_actuelle || ligne_precedente - i == ligne_actuelle - colonne_actuelle)
            return 0;
    }
    return (1);
}

void backtrack(int *positions, int colonne, int size)
{
    if ( colonne == size)
    {
        for (int i = 0; i < size; i++)
        {
            if (i > 0)
                printf(" ");
            printf("%d", positions[i]);
        }
        printf("\n");
        return;
    }//essayer chaque ligne dans la colonne actuelle
    for (int ligne = 0; ligne < size; ligne++)
    {
        if (is_safe(positions, colonne, ligne))
        {
            positions[colonne] = ligne;
            backtrack(positions, colonne + 1, size);
        }
    }

}

int main(int argc, char **argv)
{
    if (argc < 2)
        return (1);
    int size = atoi(argv[1]);
    if (size <= 0)
        return 1;
    int positions[size];
    backtrack(positions, 0, size);
    return (0);
} 



#include <stdio.h>
#include <stdlib.h>
/*n → taille de l’échiquier (N×N) et nombre de reines à placer.
board → tableau dynamique qui stocke la ligne de la reine pour chaque colonne.
Exemple : si board[2] = 3, ça veut dire que la reine de la colonne 2 est sur la ligne 3.*/
int	n; 
int	*board;
//affichage de la solution
void	print_solution(void)
{
	int	i = 0;

	while (i < n)
	{
		printf("%d", board[i]);
		if (i < n - 1)
			printf(" ");
		i++;
	}
	printf("\n");
}/*Parcourt toutes les colonnes (i = 0 → n-1)
Affiche la ligne où est placée la reine dans chaque colonne
Sépare par un espace, sauf après la dernière
Ajoute un saut de ligne à la fin*/

int	ft_abs(int nbr)
{
	if (nbr < 0)
		return (-nbr);
	return (nbr);
}
/*Simple fonction pour calculer la valeur absolue.
Utilisée pour vérifier les diagonales.*/

int	is_safe(int ligne, int col)
{
	int	i = 0;

	while (i < col)
	{
		if (board[i] == ligne)
			return (0);
		if (ft_abs(board[i] - ligne) == ft_abs(i - col))
			return (0);
		i++;
	}
	return (1);
}//Vérifier si une position est sûre
/*Pour chaque colonne déjà remplie (0 → col-1) :
Même ligne : board[i] == ligne
On ne peut pas mettre 2 reines sur la même ligne.
Même diagonale : ft_abs(board[i] - ligne) == ft_abs(i - col)
La différence de lignes = différence de colonnes → diagonale.
Si aucune menace → retourne 1 (sûr), sinon 0 (pas sûr).*/

void	solve(int col)
{
	int	ligne = 0;

	if (col == n)
	{
		print_solution();
		return ;
	}
	while (ligne < n)
	{
		if (is_safe(ligne, col))
		{
			board[col] = ligne;
			solve(col + 1);
		}
		ligne++;
	}
}/*Principe :
col → colonne actuelle où on essaie de placer une reine
Cas base : col == n
Toutes les reines sont placées → on affiche la solution
Sinon :
On parcourt toutes les lignes possibles pour cette colonne
Si c’est sûr (is_safe) :
on place la reine board[col] = row
on appelle récursivement pour la colonne suivante
C’est du backtracking classique :
Si un placement mène à un blocage, la récursion revient en arrière et teste une autre ligne.*/

int main(int argc, char **argv)
{
    if (argc != 2)
        return (1);

    n = atoi(argv[1]);
    if (n <= 0)
        return (0);

    board = malloc(sizeof(int) * n);
    if (!board)
        return (1);

    solve(0); // <== commencer à la colonne 0
    free(board);
    return (0);
}
/*Vérifie qu’on a un argument (la taille N)
Convertit l’argument en entier (atoi)
Alloue le tableau board
Lance le backtracking avec solve(0)
Libère la mémoire après usage*/

/*
