/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_push.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+        
	+:+     */
/*   By: kitang <kitang@student.42.fr>              +#+  +:+      
	+#+        */
/*                                                +#+#+#+#+#+  
	+#+           */
/*   Created: 2026/11/30 14:17:00 by kitang            #+#    #+#             */
/*   Updated: 2026/11/30 14:17:00 by kitang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push_top(t_stack *src, t_stack *dest)
{
	t_node	*node;

	if (src == NULL || dest == NULL || src->size == 0 || src->top == NULL)
		return ;
	node = src->top;
	src->top = node->next;
	if (src->top != NULL)
		src->top->prev = NULL;
	else
		src->bottom = NULL;
	src->size--;
	node->prev = NULL;
	node->next = dest->top;
	if (dest->top != NULL)
		dest->top->prev = node;
	else
		dest->bottom = node;
	dest->top = node;
	dest->size++;
}

void	pa(t_stack *a, t_stack *b, t_bench *bench)
{
	if (a == NULL || b == NULL || b->size == 0 || b->top == NULL)
		return ;
	push_top(b, a);
	ft_putstring("pa\n");
	if (bench != NULL)
		record_op(bench, &bench->pa);
}

void	pb(t_stack *a, t_stack *b, t_bench *bench)
{
	if (a == NULL || b == NULL || a->size == 0 || a->top == NULL)
		return ;
	push_top(a, b);
	ft_putstring("pb\n");
	if (bench != NULL)
		record_op(bench, &bench->pb);
}
