/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkuay <wkuay@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 17:58:26 by kitang            #+#    #+#             */
/*   Updated: 2026/12/01 12:45:56 by wkuay            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	init_stack(t_stack *stack)
{
	stack->top = NULL;
	stack->bottom = NULL;
	stack->size = 0;
}

static void	free_stack(t_stack *stack)
{
	t_node	*curr;
	t_node	*next;

	if (stack == NULL)
		return ;
	curr = stack->top;
	while (curr != NULL)
	{
		next = curr->next;
		free(curr);
		curr = next;
	}
	stack->top = NULL;
	stack->bottom = NULL;
	stack->size = 0;
}

static int	exit_error(t_stack *a, t_stack *b)
{
	free_stack(a);
	free_stack(b);
	write(2, "Error\n", 6);
	return (1);
}

int	main(int argc, char **argv)
{
	t_stack		a;
	t_stack		b;
	t_bench		bench;
	t_strategy	strat;

	if (argc < 2)
		return (0);
	init_stack(&a);
	init_stack(&b);
	init_bench(&bench);
	if (parse_strategy_argv(argc, argv, &strat, &bench.enabled) == 0)
		return (exit_error(&a, &b));
	if (parse_args(argc, argv, &a) == 0)
		return (exit_error(&a, &b));
	bench.disorder = compute_disorder(&a);
	if (bench.disorder > 0.0)
		dispatch_sort(&a, &b, &bench, strat);
	free_stack(&a);
	free_stack(&b);
	return (0);
}
