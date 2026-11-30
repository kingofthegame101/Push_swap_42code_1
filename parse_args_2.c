/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args_2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+        
	+:+     */
/*   By: kitang <kitang@student.42.fr>              +#+  +:+      
	+#+        */
/*                                                +#+#+#+#+#+  
	+#+           */
/*   Created: 2026/11/30 14:21:07 by kitang            #+#    #+#             */
/*   Updated: 2026/11/30 14:21:07 by kitang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	stack_append(t_stack *stack, int value)
{
	t_node	*new_node;

	if (stack == NULL)
		return (0);
	new_node = malloc(sizeof(t_node));
	if (new_node == NULL)
		return (0);
	new_node->value = value;
	new_node->index = -1;
	new_node->next = NULL;
	new_node->prev = stack->bottom;
	if (stack->bottom != NULL)
		stack->bottom->next = new_node;
	else
		stack->top = new_node;
	stack->bottom = new_node;
	stack->size++;
	return (1);
}

int	parse_args(int argc, char **argv, t_stack *stack)
{
	char	**tokens;
	int		i;

	if (argv == NULL || stack == NULL)
		return (0);
	i = 1;
	while (i < argc)
	{
		tokens = ft_split(argv[i], ' ');
		if (tokens == NULL || tokens[0] == NULL)
		{
			free_tokens(tokens);
			return (0);
		}
		if (process_tokens(tokens, stack) == 0)
		{
			free_tokens(tokens);
			return (0);
		}
		free_tokens(tokens);
		i++;
	}
	return (1);
}
