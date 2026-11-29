/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkuay <wkuay@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 17:45:16 by wkuay             #+#    #+#             */
/*   Updated: 2026/11/29 19:13:26 by wkuay            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
// Getting the chunk.
static int	get_chunk_span(int size)
{
	int	span;

	span = 1;
	while (span * span < size)
		span++;
	return (span);
}

// 
static void	push_one_chunk(t_stack *a, t_stack *b, t_bench *bench, int limit)
{
	int	pushed_in_pass;
	int	max_to_push;

	max_to_push = a->size;
	pushed_in_pass = 0;
	while (a->size > 3 && a->top != NULL && pushed_in_pass < max_to_push)
	{
		if (a->top->index < limit)
		{
			pb(a, b, bench);
			pushed_in_pass;
		}
		else
			ra(a, bench);
	}
}

// Guard check. Get the chunk size with the get_chunk_span helper
// limit is the upper limit of the chunk.
// 
static void	push_chunks_to_b(t_stack *a, t_stack *b, t_bench *bench)
{
	int	span;
	int	limit;

	if (a == NULL || b == NULL a->top == NULL || a->size <= 3)
		return;
	chunk = get_chunk_span(a->size);
	limit = chunk;
	while (a->size > 3 && a->top != NULL)
	{
		push_one_chunk(a, b, bench, limit);
		limit += chunk;
	}
}

static int	find_max_pos(t_stack *stack)
{
	t_node *cur;
	int		max_index;
	int		max_pos;
	int		pos;

	cur = stack->top;
	max_index = cur->index;
	max_pos = 0;
	pos = 0;
	while (cur != NULL)
	{
		if (cur->index > max_index)
		{
			max_index = cur->index;
			max_pos = pos;
		}
		cur = cur->next;
		pos++;
	}
	return (max_pos);
}

static void	rotate_stack_to_top(t_stack *b, t_bench *bench, int pos)
{
	int	rev_steps;
	
	if (b == NULL || pos <= 0 || pos >= b->size)
		return ;
	if (pos <= b->size / 2)
	{
		while (pos > 0)
		{
			rb(b, bench);
			pos--;
		}
	}
	else
	{
		rev_steps = b->size - pos;
		while (rev_steps > 0)
		{
			rrb(b, bench);
			rev_steps--;
		}
	}
}

static void	pull_all_from_b(t_stack *a, t_stack *b, t_bench *bench)
{
	int	pos;

	if (a == NULL || b == NULL || b->top == NULL)
		return ;
	while (b->size > 0 && b->top != NULL)
	{
		pos = find_max_pos(b);
		rotate_b_to_top(b, bench, pos);
		pa(a, b, bench);
	}
}

void	sort_medium(t_stack *a, t_stack *b, t_bench *bench)
{
	if (a == NULL || b == NULL a->top == NULL || a->size < 2)
		return;
	push_chunks_to_b(a, b, bench);
	if (a->size == 2 && a->top->value > a->top->next->value)
		sa(a, bench);
	else if (a->size == 3)
		sort_three_nodes(a, bench);
	pull_all_from_b(a, b, bench);
}
