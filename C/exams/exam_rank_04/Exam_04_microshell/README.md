🎯 But du programme

Implémenter un mini-shell qui exécute des commandes avec :

; → exécution séquentielle

| → pipes

cd → built-in

execve, fork, pipe, dup2, waitpid

🔴 Gestion des erreurs

Toutes les erreurs → stderr (fd 2) avec write

fatal() :

erreurs système critiques (fork, pipe, dup, dup2)

affiche error: fatal et quitte le programme

🧩 Parsing

On avance dans argv

On compte les arguments jusqu’à | ou ;

argv[i] = NULL pour découper proprement la commande avant execve

🏠 Pourquoi cd est spécial

cd modifie le processus courant

Si on le fork → le parent ne change pas de dossier

Donc cd est exécuté sans fork

Vérifie :

exactement 1 argument

chdir retourne 0

▶️ Commande simple / ;

fork

Enfant :

redirection stdin (dup2(tmp_fd, STDIN))
execve

Parent :

ferme les fd

attend tous les enfants (waitpid(-1))

reset stdin (dup(STDIN))

👉 ; = exécution séquentielle

🔗 Pipe |

pipe(fd)

fork

Enfant :

stdout → fd[1]

ferme fd inutiles

execve

Parent :

ferme write

tmp_fd = fd[0] (sera le stdin de la prochaine commande)

👉 | = sortie → entrée

📌 Rôle clé de tmp_fd

Sauvegarde le stdin courant

Permet d’enchaîner les pipes

Toujours fermé quand inutile (pas de fuites)

🧠 Pourquoi execve est dans l’enfant

execve remplace le processus

Le shell (parent) doit survivre

Si execve échoue → message + exit(1)

⏳ Pourquoi waitpid(-1)

Attend tous les processus enfants

Nécessaire pour ;

Évite les zombies

🧼 Discipline file descriptors

Chaque dup / pipe → close correspondant

Sinon : blocage ou fuite FD ❌

« Le parent gère le flux et l’environnement, les enfants exécutent les commandes, et tmp_fd permet de chaîner correctement les pipes tout en gardant un stdin propre. »



# microshell
exam_04
while (av not empty)
{
    parse next command until ; or |
    
    if command == "cd"
    {
        if argc != 2
            error: cd: bad arguments
        else if chdir(av[1]) fails
            error: cd: cannot change directory to av[1]
    }
    else
    {
        if next separator == "|"
        {
            pipe(fd)
            fork()
            if child:
                dup2(in_fd, STDIN_FILENO)
                dup2(fd[1], STDOUT_FILENO)
                close(fd[0]), close(fd[1])
                execve(...)
            else parent:
                close(in_fd), close(fd[1])
                in_fd = fd[0]
        }
        else
        {
            fork()
            if child:
                dup2(in_fd, STDIN_FILENO)
                execve(...)
            else parent:
                close(in_fd)
                waitpid all
                in_fd = dup(STDIN_FILENO)
        }
    }

    move to next command
}

