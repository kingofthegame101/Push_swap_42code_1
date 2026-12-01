/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args_2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kitang <kitang@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 18:10:26 by kitang            #+#    #+#             */
/*   Updated: 2026/11/30 18:10:26 by kitang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	stack_append(t_stack *stack, int value)
{
	t_node	*new_node;

	if (stack == NULL)
		return (0);
	new_node = malloc(sizeof(t_node));
	if (new_node == NULL)
		return (0);
	new_node->value = value;
	new_node->index = -1;
	new_node->next = NULL;
	new_node->prev = stack->bottom;
	if (stack->bottom != NULL)
		stack->bottom->next = new_node;
	else
		stack->top = new_node;
	stack->bottom = new_node;
	stack->size++;
	return (1);
}

static t_strategy	match_strategy(const char *arg)
{
	if (arg == NULL)
		return (STRAT_NONE);
	if (ft_strcmp(arg, "--simple") == 0 || ft_strcmp(arg, "simple") == 0)
		return (STRAT_SIMPLE);
	if (ft_strcmp(arg, "--medium") == 0 || ft_strcmp(arg, "medium") == 0)
		return (STRAT_MEDIUM);
	if (ft_strcmp(arg, "--complex") == 0 || ft_strcmp(arg, "complex") == 0)
		return (STRAT_COMPLEX);
	if (ft_strcmp(arg, "--adaptive") == 0 || ft_strcmp(arg, "adaptive") == 0)
		return (STRAT_ADAPTIVE);
	return (STRAT_NONE);
}

int	parse_args(int argc, char **argv, t_stack *stack)
{
	char	**tokens;
	int		i;

	if (argv == NULL || stack == NULL)
		return (0);
	i = 0;
	while (++i < argc)
	{
		if (match_strategy(argv[i]) != STRAT_NONE
			|| ft_strcmp(argv[i], "--bench") == 0)
			continue ;
		tokens = ft_split(argv[i], ' ');
		if (tokens == NULL || tokens[0] == NULL
			|| process_tokens(tokens, stack) == 0)
		{
			free_tokens(tokens);
			return (0);
		}
		free_tokens(tokens);
	}
	return (1);
}

int	parse_strategy_argv(int argc, char **argv, t_strategy *strat, int *bench_on)
{
	int			i;
	t_strategy	found;

	if (argv == NULL || strat == NULL)
		return (0);
	*strat = STRAT_NONE;
	if (bench_on != NULL)
		*bench_on = 0;
	i = 0;
	while (++i < argc)
	{
		found = match_strategy(argv[i]);
		if (found != STRAT_NONE)
		{
			if (*strat != STRAT_NONE && *strat != found)
				return (0);
			*strat = found;
		}
		else if (bench_on != NULL && ft_strcmp(argv[i], "--bench") == 0)
			*bench_on = 1;
	}
	if (*strat == STRAT_NONE)
		*strat = STRAT_ADAPTIVE;
	return (1);
}

void	dispatch_sort(t_stack *a, t_stack *b, t_bench *bench, t_strategy strat)
{
	if (a == NULL || b == NULL || a->size < 2)
		return ;
	if (strat == STRAT_SIMPLE)
		sort_simple(a, b, bench);
	else if (strat == STRAT_MEDIUM)
		sort_medium(a, b, bench);
	else if (strat == STRAT_COMPLEX)
		sort_complex(a, b, bench);
	else if (strat == STRAT_ADAPTIVE)
		sort_adaptive(a, b, bench);
}
