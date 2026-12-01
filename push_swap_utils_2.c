/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args_2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kitang <kitang@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 18:10:26 by kitang            #+#    #+#             */
/*   Updated: 2026/11/30 18:10:26 by kitang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_strcmp(const char *s1, const char *s2)
{
	size_t	i;

	if (s1 == NULL || s2 == NULL)
		return (0);
	i = 0;
	while (s1[i] != '\0' && s1[i] == s2[i])
		i++;
	return ((unsigned char)(s1[i]) - (unsigned char)(s2[i]));
}

static int	count_smaller(t_stack *a, int value)
{
	t_node	*cur;
	int		count;

	count = 0;
	cur = a->top;
	while (cur != NULL)
	{
		if (cur->value < value)
			count++;
		cur = cur->next;
	}
	return (count);
}

void	assign_indices(t_stack *a)
{
	t_node *cur;

	if (a == NULL || a->top == NULL)
		return ;
	cur = a->top;
	while (cur != NULL)
	{
		cur->index = count_smaller(a, cur->value);
		cur = cur->next;
	}
}

void	init_bench(t_bench *bench)
{
	if (bench == NULL)
		return ;
	bench->enabled = 0;
	bench->disorder = 0.0;
	bench->strategy_name = NULL;
	bench->complexity = NULL;
	bench->total_ops = 0;
	bench->sa = 0;
	bench->sb = 0;
	bench->ss = 0;
	bench->pa = 0;
	bench->pb = 0;
	bench->ra = 0;
	bench->rb = 0;
	bench->rr = 0;
	bench->rra = 0;
	bench->rrb = 0;
	bench->rrr = 0;
}
