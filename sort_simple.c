/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkuay <wkuay@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 17:45:19 by wkuay             #+#    #+#             */
/*   Updated: 2026/11/29 19:13:18 by wkuay            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
// Selection sort

// Scan the stack from top to bottom and return the index
// of the smallest value.
// Initialise traversal starting from stack->top and its
// value. min_pos and pos start at index 0.
// Walk through the stack and if cur->value < min_val, update
// the cur->value and min_pos.
// Then continue moving until end of stack and return min_pos.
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

// Guard when stack is NULL or pos is outside range.
// Based on the find_min_pos min_pos value, it determines whether
// min_pos is closer to top or bottom of the stack.
// pos is the index in which min_value is in the stack
// rev_steps is a->size - pos to determine how many steps to the bottom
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

// All the if else conditions are to determine the sorting order
// Eg. to visualise each of the condition sorting
// if (top > mid && mid < bot && top < bot) [20, 10, 30], 
// else if (top > mid && mid > bot) [30, 20, 10], 
// else if (top > mid && mid < bot && top > bot) [30, 10, 20], 
// else if (top < mid && mid > bot && top < bot) [10, 30, 20],
// else if (top < mid && mid > bot && top > bot) [20, 30, 10]
static void	sort_three_nodes(t_stack *a, t_bench *bench)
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
		sa(a, bench);
	else if (top < mid && mid > bot && top > bot)
		rra(a, bench);
}

// Guard check. Then if stack a size > 3, find_min_pos
// then bring it to the top by the shortest path and push it
// to stack b.
// If size is 2 and top value is greater than bottom value, swap.
// If size is 3, use sort_three_nodes.
// Last step is to push all stack b value back to stack a.
// Stack b is sorted in descending order.
void	sort_simple(t_stack *a, t_stack *b, t_bench *bench)
{
	int	pos;

	if (a == NULL || b == NULL || a->size < 2)
		return ;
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
