/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_rotate.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kitang <kitang@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:16:49 by kitang            #+#    #+#             */
/*   Updated: 2026/11/30 14:16:49 by kitang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate_one(t_stack *stack)
{
	t_node	*first;

	if (stack == NULL || stack->size < 2 || stack->top == NULL
		|| stack->bottom == NULL)
		return ;
	first = stack->top;
	stack->top = first->next;
	stack->top->prev = NULL;
	first->next = NULL;
	first->prev = stack->bottom;
	stack->bottom->next = first;
	stack->bottom = first;
}

void	ra(t_stack *a, t_bench *bench)
{
	if (a == NULL || a->size < 2 || a->top == NULL || a->bottom == NULL)
		return ;
	rotate_one(a);
	ft_putstring("ra\n");
	if (bench != NULL)
		record_op(bench, &bench->ra);
}

void	rb(t_stack *b, t_bench *bench)
{
	if (b == NULL || b->size < 2 || b->top == NULL || b->bottom == NULL)
		return ;
	rotate_one(b);
	ft_putstring("rb\n");
	if (bench != NULL)
		record_op(bench, &bench->rb);
}

void	rr(t_stack *a, t_stack *b, t_bench *bench)
{
	int	can_rot_a;
	int	can_rot_b;

	can_rot_a = (a != NULL && a->size >= 2 && a->top != NULL
			&& a->bottom != NULL);
	can_rot_b = (b != NULL && b->size >= 2 && b->top != NULL
			&& b->bottom != NULL);
	if (can_rot_a == 0 && can_rot_b == 0)
		return ;
	if (can_rot_a != 0)
		rotate_one(a);
	if (can_rot_b != 0)
		rotate_one(b);
	ft_putstring("rr\n");
	if (bench != NULL)
		record_op(bench, &bench->rr);
}
