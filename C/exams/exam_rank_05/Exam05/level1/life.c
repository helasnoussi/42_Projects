
#include "life.h"

int init_game(t_game* game, char* argv[])
{
	game->width = atoi(argv[1]);
	game->height = atoi(argv[2]);
	game->iterations = atoi(argv[3]);
	game->alive = 'O';
	game->dead = ' ';
	game->i = 0;
	game->j = 0;
	game->draw = 0;
	game->board = (char**)malloc((game->height) * sizeof(char *));
	if(!(game->board))
		return(-1);
	for(int i = 0; i < game->height; i++)
	{
		game->board[i] = (char *)malloc((game->width) * sizeof(char));
		if(!(game->board[i])) {
			free_board(game);
			return(-1);
		}
		for(int j = 0; j < game->width; j++)
		{
			game->board[i][j] = ' ';
		}
	}
	return(0);
}

void fill_board(t_game* game)
{
	char buffer;
	int flag;

	while(read(STDIN_FILENO, &buffer, 1) == 1)
	{
		flag = 0;
		switch (buffer)
		{
		case 'w':
			if(game->i > 0)
			game->i--;
			break;
		case 's':
			if(game->i < (game->height - 1))
			game->i++;
			break;
		case 'a':
			if(game->j > 0)
			game->j--;
			break;
		case 'd':
			if(game->j < (game->width - 1))
			game->j++;
			break;
		case 'x':
			game->draw = !(game->draw);
			break;
		default:
			flag = 1;
			break;
		}

		if(game->draw && (flag == 0))
		{
			if((game->i >= 0 )&& (game->i < game->height) && (game->j >= 0) && (game->j < game->width))
				game->board[game->i][game->j] = game->alive;
		}
	}
}
int count_neighbors(t_game* game, int i, int j)/*game : pointeur vers ta structure de jeu (contient la grille, largeur, hauteur…)
i, j : position de la cellule actuelle
La fonction retourne : le nombre de voisins vivants Ça parcourt toutes les positions autour*/
{
	int count = 0;
	for(int di = -1; di < 2; di++)//di = déplacement vertical (haut/bas)
	{
		for(int dj = -1; dj < 2; dj++) //dj = déplacement horizontal (gauche/droite)
		{
			if((di == 0) && (dj == 0)) // On ignore la case elle-même
				continue;

			int ni = i + di; //Calcul de la position voisine
			int nj = j + dj;//On calcule les coordonnées d’un voisin
			if((ni >= 0) && (nj >=0) && (ni < game->height) && (nj < game->width)) //On vérifie que la case est dans la grille Sinon, on ignore (pas de wrap-around ici)
			{
				if(game->board[ni][nj] == game->alive)// comptage des vivants Si la cellule voisine est vivante → on incrémente
					count++;
			}
		}
	}
	return(count);
}

int play(t_game* game) //on ne modifies jamais la grille actuelle directement on crée une nouvelle grille (temp), tu la remplis, puis on remplaces l’ancienne
{
	char** temp = (char**)malloc((game->height) * sizeof(char *));//allocation de la nouvelle grille, on cree un tableau de lignes (pointeurs)
	if(!temp)
		return(-1); 
	for(int i = 0; i < game->height; i++)
	{
		temp[i] = (char *)malloc((game->width) * sizeof(char));//pour chaque ligne on cree des colonnes donc une grille 2D tmp[hight][width]
		if(!(temp[i]))
			return(-1);
	}

	for(int i = 0; i < game->height; i++)//on parcours la grille chaque cellule (i, j)
	{
		for(int j = 0; j < game->width; j++)
		{
			int neighbors = count_neighbors(game, i, j);//compter les voisins
			if(game->board[i][j] == game->alive) //si la cellule est vivante 
			{
				if(neighbors == 2 || neighbors == 3) //survit si 2 a 3 voisins
				{
					temp[i][j] = game->alive;
				}
				else
					temp[i][j] = game->dead; //sinon meurt
			}
			else//si la cellule est morte
			{
				if(neighbors == 3) //Naît si exactement 3 voisins 
				{
					temp[i][j] = game->alive;
				}
				else
					temp[i][j] = game->dead; //Sinon reste morte
			}
		}
	}
	free_board(game); //supprimes l’ancienne grille
	game->board = temp;//remplaces par la nouvelle
	return(0); //tout s'est bien passe
}

void print_board(t_game* game)
{
	for(int i = 0; i < game->height; i++)
	{
		for(int j = 0; j < game->width; j++)
		{
			putchar(game->board[i][j]);
		}
		putchar('\n');
	}
}

void free_board(t_game* game)
{
	if(game->board)
	{
		for(int i = 0; i < game->height; i++)
		{
			if(game->board[i])
				free(game->board[i]);
		}
		free(game->board);
	}
}

int main(int argc, char* argv[])
{
	if(argc != 4)
		return (1);

	t_game game;

	if(init_game(&game, argv) == -1)
		return(1);

	fill_board(&game);

	for(int i = 0; i < game.iterations; i++) {
		if(play(&game) == -1) {
			free_board(&game);
			return(1);
		}
	}
	print_board(&game);
	free_board(&game);

	return (0);
}