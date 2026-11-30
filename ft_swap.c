/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_swap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kitang <kitang@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:21:50 by kitang            #+#    #+#             */
/*   Updated: 2026/11/30 14:21:50 by kitang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	swap_top_two(t_stack *stack)
{
	t_node	*first;
	t_node	*second;

	if (stack == NULL || stack->size < 2 || stack->top == NULL
		|| stack->top->next == NULL)
		return ;
	first = stack->top;
	second = first->next;
	first->next = second->next;
	if (second->next != NULL)
		second->next->prev = first;
	second->prev = NULL;
	second->next = first;
	first->prev = second;
	stack->top = second;
	if (stack->size == 2)
		stack->bottom = first;
}

void	sa(t_stack *a, t_bench *bench)
{
	if (a == NULL || a->size < 2 || a->top == NULL || a->top->next == NULL)
		return ;
	swap_top_two(a);
	ft_putstring("sa\n");
	if (bench != NULL)
		record_op(bench, &bench->sa);
}

void	sb(t_stack *b, t_bench *bench)
{
	if (b == NULL || b->size < 2 || b->top == NULL || b->top->next == NULL)
		return ;
	swap_top_two(b);
	ft_putstring("sb\n");
	if (bench != NULL)
		record_op(bench, &bench->sb);
}

void	ss(t_stack *a, t_stack *b, t_bench *bench)
{
	int	can_swap_a;
	int	can_swap_b;

	can_swap_a = (a != NULL && a->size >= 2 && a->top != NULL
			&& a->top->next != NULL);
	can_swap_b = (b != NULL && b->size >= 2 && b->top != NULL
			&& b->top->next != NULL);
	if (can_swap_a == 0 && can_swap_b == 0)
		return ;
	if (can_swap_a != 0)
		swap_top_two(a);
	if (can_swap_b != 0)
		swap_top_two(b);
	ft_putstring("ss\n");
	if (bench != NULL)
		record_op(bench, &bench->ss);
}
