/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_quotes.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:44:27 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/10 12:05:22 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "parsing.h"
#include <stdlib.h>

char	*remove_quotes(char *str)
{
	char	*result;
	int		i;
	int		j;
	char	in_quote;

	if (!str)
		return (NULL);
	result = malloc(sizeof(char) * (ft_strlen(str) + 1));
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	in_quote = 0;
	while (str[i])
	{
		if ((str[i] == '"' || str[i] == 39) && !in_quote)
			in_quote = str[i];
		else if (str[i] == in_quote)
			in_quote = 0;
		else
			result[j++] = str[i];
		i++;
	}
	result[j] = '\0';
	return (result);
}

t_token	*token_quote_cleanup(t_token *token_list_head)
{
	t_token	*temp;
	char	*new_content;

	temp = token_list_head;
	while (temp)
	{
		if (temp->content && temp->token_type == WORD)
		{
			new_content = remove_quotes(temp->content);
			if (!new_content)
				return (NULL);
			free(temp->content);
			temp->content = new_content;
		}
		temp = temp->next;
	}
	return (token_list_head);
}
