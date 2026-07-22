#include <stdio.h>
#include <stdlib.h>

void    print_subset(int *subset, int size) //Affiche un sous-ensemble (subset) de taille size
{
    for (int i = 0; i < size; i++) //Parcourt tous les éléments du sous-ensemble
    {
        if (i > 0)
            printf(" "); // Ajoute un espace entre les nombres (pas avant le premier)
        printf("%d", subset[i]); //Affiche l’élément courant
    }
    printf("\n");
}

void    backtrack(int *arr, int n, int target, int idx, int sum, int *subset, int size) 
//Explore toutes les combinaisons possibles des éléments de arr pour trouver celles dont la somme vaut target.
{
    if (sum == target)
        print_subset(subset, size); //Si la somme actuelle est égale à la cible → on affiche le sous-ensemble
    if (idx == n) //Si on a parcouru tout le tableau → on arrête cette branche
        return;
    for (int i = idx; i < n; i++) //Essaie chaque élément à partir de idx
    {
        subset[size] = arr[i]; //Ajoute arr[i] au sous-ensemble courant
        backtrack(arr, n, target, i + 1, sum + arr[i], subset, size + 1);
    }
    /*Appel récursif :
i + 1 → évite de reprendre le même élément
sum + arr[i] → met à jour la somme
size + 1 → ajoute un élément au sous-ensemble*/
}

int main(int argc, char **argv)
{
    if (argc < 2) //Si aucun argument → erreur
        return 1;
    int target = atoi(argv[1]); //Convertit le premier argument en entier
    int n = argc - 2; 
    int arr[n];
    int subset[n];
    //n = nombre d’éléments fournis, arr : nombres à utiliser,
    //subset : tableau temporaire pour stocker les sous-ensembles
    for (int i = 0; i < n; i++) //Remplissage du tableau
        arr[i] = atoi(argv[i + 2]); //Convertit les arguments en entiers
        //Ignore argv[0] (nom du programme) et argv[1] (target)
    backtrack(arr, n, target, 0, 0, subset,0); //Démarre la recherche :index = 0, somme = 0,sous-ensemble vide
    return 0;
}

/*Paramètres
arr : tableau de nombres
n : taille du tableau
target : somme recherchée
idx : index de départ (évite de réutiliser les mêmes éléments)
sum : somme actuelle
subset : sous-ensemble en cours de construction
size : taille actuelle du sous-ensemble*/
