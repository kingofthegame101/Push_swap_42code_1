/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kitang <kitang@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:17:22 by kitang            #+#    #+#             */
/*   Updated: 2026/11/30 14:17:22 by kitang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	parse_sign(const char *s, int *i)
{
	if (s == NULL || i == NULL)
		return (1);
	if (s[*i] == '+' || s[*i] == '-')
	{
		if (s[*i] == '-')
		{
			(*i)++;
			return (-1);
		}
		(*i)++;
	}
	return (1);
}

static int	parse_int_inputs(const char *s, int *out)
{
	unsigned long	val;
	int				sign;
	int				i;

	if (s == NULL || out == NULL || s[0] == '\0')
		return (0);
	i = 0;
	sign = parse_sign(s, &i);
	if (s[i] < '0' || s[i] > '9')
		return (0);
	val = 0;
	while (s[i] >= '0' && s[i] <= '9')
	{
		if ((sign == 1 && val > (unsigned long)INT_MAX)
			|| (sign == -1 && val > -(unsigned long)INT_MIN))
			return (0);
		val = val * 10 + (s[i] - '0');
		i++;
	}
	if (s[i] != '\0')
		return (0);
	*out = (long)(val * sign);
	return (1);
}

static int	is_duplicate(t_stack *stack, int value)
{
	t_node	*current;

	if (stack == NULL)
		return (0);
	current = stack->top;
	while (current != NULL)
	{
		if (current->value == value)
			return (1);
		current = current->next;
	}
	return (0);
}

void	free_tokens(char **tokens)
{
	int	i;

	if (tokens == NULL)
		return ;
	i = 0;
	while (tokens[i] != NULL)
	{
		free(tokens[i]);
		i++;
	}
	free(tokens);
}

int	process_tokens(char **tokens, t_stack *stack)
{
	int	i;
	int	nbr;

	i = 0;
	while (tokens[i] != NULL)
	{
		if (parse_int_inputs(tokens[i], &nbr) == 0)
			return (0);
		if (is_duplicate(stack, nbr) != 0)
			return (0);
		if (stack_append(stack, nbr) == 0)
			return (0);
		i++;
	}
	return (1);
}
