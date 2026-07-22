/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 18:13:24 by smarceny          #+#    #+#             */
/*   Updated: 2026/01/05 16:04:18 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "minishell.h"
#include "libft.h"

void	display_eof_msg(char *word)
{
	ft_putstr_fd("minishell: warning: \
		here-document delimited by end-of-file (wanted `", 2);
	ft_putstr_fd(word, 2);
	ft_putstr_fd("')\n", 2);
}

void	display_token_msg(void)
{
	ft_putstr_fd("minishell: syntax error near unexpected token `newline\n", 2);
}

void	display_export_msg(char *identifier)
{
	char	*res;

	res = ft_strjoin("minishell: export: `", identifier);
	res = ft_strjoin_free(res, "': not a valid identifier\n");
	ft_putstr_fd(res, 2);
	free(res);
}

void	display_error_msg(char *word, char *error)
{
	char	*res;

	res = ft_strjoin("minishell: ", word);
	res = ft_strjoin_free(res, ": ");
	res = ft_strjoin_free(res, error);
	res = ft_strjoin_free(res, "\n");
	ft_putstr_fd(res, 2);
	free(res);
}
