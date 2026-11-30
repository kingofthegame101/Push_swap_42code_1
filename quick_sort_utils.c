/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quick_sort_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kitang <kitang@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 10:50:53 by kitang            #+#    #+#             */
/*   Updated: 2026/11/30 17:21:59 by kitang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	get_median(t_stack *s, int len)
{
	t_node	*curr;
	t_node	*cmp;
	int		i;
	int		j;
	int		smaller;

	curr = s->top;
	i = -1;
	while (++i < len && curr != NULL)
	{
		smaller = 0;
		cmp = s->top;
		j = -1;
		while (++j < len && cmp != NULL)
		{
			if (curr->value > cmp->value)
				smaller++;
			cmp = cmp->next;
		}
		if (smaller == len / 2)
			return (curr->value);
		curr = curr->next;
	}
	return (s->top->value);
}

void	sort_three_top_a(t_stack *a, t_bench *bench)
{
	int	v0;
	int	v1;
	int	v2;

	v0 = a->top->value;
	v1 = a->top->next->value;
	v2 = a->top->next->next->value;
	if (v0 > v1 && v0 > v2)
	{
		sa(a, bench);
		ra(a, bench);
		sa(a, bench);
		rra(a, bench);
	}
	else if (v1 > v0 && v1 > v2)
	{
		ra(a, bench);
		sa(a, bench);
		rra(a, bench);
	}
	if (a->top->value > a->top->next->value)
		sa(a, bench);
}

void	base_case_a(t_stack *a, t_bench *bench, int len)
{
	if (len == 2 && a->top->value > a->top->next->value)
		sa(a, bench);
	else if (len == 3)
		sort_three_top_a(a, bench);
}

void	base_case_b(t_stack *a, t_stack *b, t_bench *bench, int len)
{
	if (len == 1)
		pa(a, b, bench);
	else if (len == 2)
	{
		if (b->top->value < b->top->next->value)
			sb(b, bench);
		pa(a, b, bench);
		pa(a, b, bench);
	}
	else if (len == 3)
	{
		pa(a, b, bench);
		pa(a, b, bench);
		pa(a, b, bench);
		sort_three_top_a(a, bench);
	}
}
