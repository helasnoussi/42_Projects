/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 10:53:19 by helsnous          #+#    #+#             */
/*   Updated: 2025/06/28 19:07:47 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "../libft/libft.h"
# include "../libftprintf/ft_printf.h"
# include <ctype.h>
# include <limits.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

/* ─────────────────────── STRUCTURE ─────────────────────── */
typedef struct s_stack_node
{
	int					nbr;
	int					index;
	int					push_cost;
	bool				sup_median;
	bool				less_move;
	bool				lower_value;
	struct s_stack_node	*target_node;
	struct s_stack_node	*next;
	struct s_stack_node	*prev;
	char				**arr;
	int					count;
	int					start;
}						t_stack_node;

/* ──────────────── ARG VALIDATION & CONVERSION ───────────── */
int						is_empty_string(const char *s);
int						validate_args(char **args, t_stack_node **stack,
							int ac);
int						error_syntax(char *str_n);
int						error_duplicate(t_stack_node *a, int n);
int						ft_atoi_strict(const char *str, int *out);
int						validate_and_handle_error(char **args, char **free_ptr,
							t_stack_node **a, int ac);
char					**prepare_args(int argc, char **argv);
char					**split(char *s, char c);
void					free_stack(t_stack_node **stack);
void					ft_error(void);

/* ───────────────────── STACK SETUP ─────────────────────── */
void					init_stack_a(t_stack_node **a, char **argv);
void					add_node(t_stack_node **stack, int n);
void					current_index(t_stack_node *stack);
void					init_nodes_a(t_stack_node *a, t_stack_node *b);
void					init_nodes_b(t_stack_node *a, t_stack_node *b);
void					print_targets(t_stack_node *b);

/* ───────────────────── STACK UTILS ─────────────────────── */
int						stack_len(t_stack_node *stack);
bool					stack_sorted(t_stack_node *stack);
t_stack_node			*find_last(t_stack_node *stack);
t_stack_node			*find_min(t_stack_node *stack);
t_stack_node			*find_max(t_stack_node *stack);
t_stack_node			*get_lower_cost(t_stack_node *stack);
void					set_lower_cost(t_stack_node *stack);
void					prep_for_push(t_stack_node **stack,
							t_stack_node *target, char stack_name);
void					print_stack(const char *label, t_stack_node *stack);
void					print_instruction(const char *inst);

/* ───────────────────── STACK OPERATIONS ───────────────────── */
void					sa(t_stack_node **a, bool print);
void					sb(t_stack_node **b, bool print);
void					ss(t_stack_node **a, t_stack_node **b, bool print);
void					ra(t_stack_node **a, bool print);
void					rb(t_stack_node **b, bool print);
void					rr(t_stack_node **a, t_stack_node **b, bool print);
void					rra(t_stack_node **a, bool print);
void					rrb(t_stack_node **b, bool print);
void					rrr(t_stack_node **a, t_stack_node **b, bool print);
void					pa(t_stack_node **a, t_stack_node **b, bool print);
void					pb(t_stack_node **b, t_stack_node **a, bool print);

/* ───────────────────── SORTING ───────────────────── */
void					sort_three(t_stack_node **a);
void					sort_stacks(t_stack_node **a, t_stack_node **b);
void					min_on_top(t_stack_node **a);
void					print_stack(const char *titre, t_stack_node *stack);

/* ───────────────────── CLEANUP ───────────────────── */
void					free_stack(t_stack_node **stack);
void					free_split(char **split);
void					free_errors(t_stack_node **a);

#endif
