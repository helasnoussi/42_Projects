/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:54:04 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/10 12:04:42 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <sys/types.h>
# include "libft.h"

int		check_path_access(char *path);
int		check_files(char **argv);
int		create_file(char *file);
int		pipex_check(char **argv, char **envp);
int		parent(char **argv, char **envp, int *fd);
int		child(char **argv, char **envp, int *fd);
char	*get_path(char *command, char **envp);
char	*check_command_access(char *command, char **envp);
char	*read_file(const char *filepath);
void	print_error(char *msg, char *arg);
void	free_paths(char **paths);
void	exec_command(char *command, char **envp);
char	*resolve_path(char *cmd, char **envp);
char	*build_path(char *dir, char *command);

#endif  /* PIPEX_H */