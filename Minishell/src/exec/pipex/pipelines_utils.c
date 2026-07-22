/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipelines_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 18:59:43 by smarceny          #+#    #+#             */
/*   Updated: 2026/01/01 19:06:02 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	set_loop_values(t_data *cache, int fd[2])
{
	fd[0] = -1;
	fd[1] = -1;
	cache->v_stdin = dup(STDIN_FILENO);
}
