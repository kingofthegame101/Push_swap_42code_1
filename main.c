/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kitang <kitang@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 17:58:26 by kitang            #+#    #+#             */
/*   Updated: 2026/11/30 17:58:28 by kitang           ###   ########.fr       */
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

int	main(int argc, char **argv)
{
	t_stack	a;
	t_stack	b;

	if (argc < 2)
		return (0);
	init_stack(&a);
	init_stack(&b);
	if (parse_args(argc, argv, &a) == 0)
	{
		free_stack(&a);
		write(2, "Error\n", 6);
		return (1);
	}
	free_stack(&a);
	free_stack(&b);
	return (0);
}
