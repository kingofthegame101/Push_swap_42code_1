/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkuay <wkuay@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 17:45:19 by wkuay             #+#    #+#             */
/*   Updated: 2026/12/01 13:13:52 by wkuay            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_min_pos(t_stack *stack)
{
	t_node	*cur;
	int		min_val;
	int		min_pos;
	int		pos;

	cur = stack->top;
	min_val = cur->value;
	min_pos = 0;
	pos = 0;
	while (cur != NULL)
	{
		if (cur->value < min_val)
		{
			min_val = cur->value;
			min_pos = pos;
		}
		cur = cur->next;
		pos++;
	}
	return (min_pos);
}

static void	bring_to_top(t_stack *a, t_bench *bench, int pos)
{
	int	rev_steps;

	if (a == NULL || pos <= 0 || pos >= a->size)
		return ;
	if (pos <= a->size / 2)
	{
		while (pos > 0)
		{
			ra(a, bench);
			pos--;
		}
	}
	else
	{
		rev_steps = a->size - pos;
		while (rev_steps > 0)
		{
			rra(a, bench);
			rev_steps--;
		}
	}
}

void	sort_three_nodes(t_stack *a, t_bench *bench)
{
	int	top;
	int	mid;
	int	bot;

	top = a->top->value;
	mid = a->top->next->value;
	bot = a->bottom->value;
	if (top > mid && mid < bot && top < bot)
		sa(a, bench);
	else if (top > mid && mid > bot)
	{
		sa(a, bench);
		rra(a, bench);
	}
	else if (top > mid && mid < bot && top > bot)
		ra(a, bench);
	else if (top < mid && mid > bot && top < bot)
	{
		sa(a, bench);
		ra(a, bench);
	}
	else if (top < mid && mid > bot && top > bot)
		rra(a, bench);
}

void	sort_simple(t_stack *a, t_stack *b, t_bench *bench)
{
	int	pos;

	if (a == NULL || b == NULL || a->size < 2)
		return ;
	if (bench && !bench->strategy_name)
	{
		bench->strategy_name = "Simple";
		bench->complexity = "O(n * n)";
	}
	while (a->size > 3)
	{
		pos = find_min_pos(a);
		bring_to_top(a, bench, pos);
		pb(a, b, bench);
	}
	if (a->size == 2 && a->top->value > a->top->next->value)
		sa(a, bench);
	else if (a->size == 3)
		sort_three_nodes(a, bench);
	while (b->size > 0)
		pa(a, b, bench);
}
