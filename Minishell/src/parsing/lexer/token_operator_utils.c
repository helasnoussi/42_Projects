/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_operator_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 00:00:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/10 12:11:59 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include <stdlib.h>

void	add_operator_token(t_token **current_token, char *command, int *i, \
		t_operator_type operator_type)
{
	char	*operator;
	int		size;

	if (operator_type == OR || operator_type == AND \
		|| operator_type == HEREDOC || operator_type == APPEND)
		size = 2;
	else
		size = 1;
	operator = extract_operator(&command[*i], size);
	if (!operator)
		return ;
	(*current_token)->next = create_token(operator, OPERATOR);
	if (!(*current_token)->next)
		return ;
	free(operator);
	(*current_token)->next->operator_type = operator_type;
}
