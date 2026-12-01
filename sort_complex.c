/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 17:54:44 by kitang            #+#    #+#             */
/*   Updated: 2026/12/01 10:59:18 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	quicksort_b(t_stack *a, t_stack *b, t_bench *bench, int len);

static void	rewind_stack(t_stack *s, t_bench *bench, int count, int is_a)
{
	if (count == s->size)
		return ;
	while (count-- > 0)
	{
		if (is_a)
			rra(s, bench);
		else
			rrb(s, bench);
	}
}

static void	quicksort_a(t_stack *a, t_stack *b, t_bench *bench, int len)
{
	int	pivot;
	int	pushed;
	int	rotated;
	int	i;

	if (len <= 3)
		return (base_case_a(a, bench, len));
	pivot = get_median(a, len);
	pushed = 0;
	rotated = 0;
	i = -1;
	while (++i < len)
	{
		if (a->top->value < pivot && ++pushed)
			pb(a, b, bench);
		else if (++rotated)
			ra(a, bench);
	}
	rewind_stack(a, bench, rotated, 1);
	quicksort_a(a, b, bench, len - pushed);
	quicksort_b(a, b, bench, pushed);
}

static void	quicksort_b(t_stack *a, t_stack *b, t_bench *bench, int len)
{
	int	pivot;
	int	pushed;
	int	rotated;
	int	i;

	if (len <= 3)
		return (base_case_b(a, b, bench, len));
	pivot = get_median(b, len);
	pushed = 0;
	rotated = 0;
	i = -1;
	while (++i < len)
	{
		if (b->top->value >= pivot && ++pushed)
			pa(a, b, bench);
		else if (++rotated)
			rb(b, bench);
	}
	rewind_stack(b, bench, rotated, 0);
	quicksort_a(a, b, bench, pushed);
	quicksort_b(a, b, bench, len - pushed);
}

void	sort_complex(t_stack *a, t_stack *b, t_bench *bench)
{
	if (bench != NULL && bench->strategy_name == NULL)
	{
		bench->strategy_name = "Complex";
		bench->complexity = "O(n log n)";
	}
	if (a == NULL || a->size <= 1)
		return ;
	quicksort_a(a, b, bench, a->size);
}
