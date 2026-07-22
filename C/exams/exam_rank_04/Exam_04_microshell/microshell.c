#include <unistd.h>     // write, fork, execve, dup, dup2, pipe, chdir, close
#include <sys/wait.h>   // waitpid
#include <string.h>     // strcmp
#include <stdlib.h>     // exit

/* ************************************************ */
/* *************** ERROR HANDLING ***************** */
/* ************************************************ */

/*
** Print an error message to STDERR.
** If arg is not NULL, print it after the message.
** Always ends with a newline.
*/
void    ft_error(char *str, char *arg)
{
    int i = 0;

    while (str[i])
        write(2, &str[i++], 1);
    if (arg)
    {
        i = 0;
        while (arg[i])
            write(2, &arg[i++], 1);
    }
    write(2, "\n", 1);
}

/*
** Fatal error: print message and exit immediately.
** Required by subject if any syscall (except execve/chdir) fails.
*/
void    fatal(void)
{
    ft_error("error: fatal", NULL);
    exit(1);
}

/* ************************************************ */
/* *************** EXECUTION *********************** */
/* ************************************************ */

/*
** Execute a command.
** - argv: command arguments
** - i: index where command stops (| or ;)
** - in_fd: input fd (previous pipe or stdin)
** - env: environment
*/
void    exec_cmd(char **argv, int i, int tmp_fd, char **env)
{
    argv[i] = NULL;                 // cut arguments at | or ;

    if (dup2(tmp_fd, STDIN_FILENO) < 0)
        fatal();
    close(tmp_fd);                   // no fd leaks

    execve(argv[0], argv, env);     // exec command
    ft_error("error: cannot execute ", argv[0]);
    exit(1);
}

/* ************************************************ */
/* ****************** MAIN ************************ */
/* ************************************************ */

int main(int ac, char **av, char **env)
{
    int     i = 0;
    int     tmp_fd;                  // current stdin
    int     fd[2];                  // pipe fd
    pid_t   pid;

    (void)ac;

    /* duplicate stdin so we can restore it */
    if ((tmp_fd = dup(STDIN_FILENO)) < 0)
        fatal();

    /* main parsing loop */
    while (av[i] && av[i + 1])
    {
        av = &av[i + 1];            // move to next command
        i = 0;

        /* find next | or ; */
        while (av[i] && strcmp(av[i], "|") && strcmp(av[i], ";"))
            i++;

        /* *************** BUILTIN CD *************** */
        if (!strcmp(av[0], "cd"))
        {
            if (i != 2)
                ft_error("error: cd: bad arguments", NULL);
            else if (chdir(av[1]) != 0)
                ft_error("error: cd: cannot change directory to ", av[1]);
        }

        /* *************** END OR ; ***************** */
        else if (i && (!av[i] || !strcmp(av[i], ";")))
        {
            if ((pid = fork()) < 0)
                fatal();
            if (pid == 0)
                exec_cmd(av, i, tmp_fd, env);
            close(tmp_fd);

            /* wait for all children before continuing */
            while (waitpid(-1, NULL, 0) > 0)
                ;

            /* reset stdin */
            if ((tmp_fd = dup(STDIN_FILENO)) < 0)
                fatal();
        }

        /* *************** PIPE ********************* */
        else if (i && !strcmp(av[i], "|"))
        {
            if ((pipe(fd) < 0)
                fatal();
            if ((pid = fork()) < 0)
                fatal();
            if (pid == 0)
            {
                if (dup2(fd[1], STDOUT_FILENO) < 0)
                    fatal();
                close(fd[0]);
                close(fd[1]);
                exec_cmd(av, i, tmp_fd, env);
            }
            close(tmp_fd);
            close(fd[1]);
            tmp_fd = fd[0];           // next command reads from pipe
        }
    }
    close(tmp_fd);
    return (0);
}
