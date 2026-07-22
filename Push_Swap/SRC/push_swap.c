/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 12:08:54 by helsnous          #+#    #+#             */
/*   Updated: 2025/06/28 12:46:20 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_empty_string(const char *s)
{
	while (*s)
	{
		if (!isspace((unsigned char)*s))
			return (0);
		s++;
	}
	return (1);
}

char	**prepare_args(int argc, char **argv)
{
	char	**args;
	int		i;

	if (argc == 2 && is_empty_string(argv[1]))
	{
		write(2, "Error\n", 6);
		exit(1);
	}
	args = NULL;
	if (argc == 2)
	{
		args = split(argv[1], ' ');
		i = 0;
		while (args[i])
			i++;
		return (args);
	}
	else
		return (&argv[1]);
}

int	validate_and_handle_error(char **args, char **free_ptr, t_stack_node **a,
		int ac)
{
	t_stack_node	*stack;

	stack = NULL;
	if (!validate_args(args, &stack, ac))
	{
		ft_putstr_fd("Error\n", 2);
		if (args != free_ptr && free_ptr != NULL)
			free_split(free_ptr);
		else if (free_ptr != NULL && free_ptr != &args[0])
			free_split(free_ptr);
		free_stack(&stack);
		return (0);
	}
	*a = stack;
	return (1);
}

int	main(int argc, char **argv)
{
	t_stack_node	*a;
	t_stack_node	*b;
	char			**args;
	char			**free_ptr;

	a = NULL;
	b = NULL;
	free_ptr = NULL;
	if (argc < 2)
		return (0);
	args = prepare_args(argc, argv);
	if (args != &argv[1])
		free_ptr = args;
	if (!validate_and_handle_error(args, free_ptr, &a, argc))
		return (1);
	if (!stack_sorted(a))
		sort_stacks(&a, &b);
	free_stack(&a);
	free_stack(&b);
	if (free_ptr)
		free_split(free_ptr);
	return (0);
}
