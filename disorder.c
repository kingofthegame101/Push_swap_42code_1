/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kitang <kitang@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 14:19:09 by kitang            #+#    #+#             */
/*   Updated: 2026/11/30 14:25:46 by kitang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"  

double	compute_disorder(t_stack *a)
{
	t_node	*i;
	t_node	*j;
	long	mistakes;
	long	total_pairs;

	if (a == NULL || a->size <= 1)
		return (0.0);
	mistakes = 0;
	total_pairs = 0;
	i = a->top;
	while (i != NULL && i->next != NULL)
	{
		j = i->next;
		while (j != NULL)
		{
			total_pairs++;
			if (i->value > j->value)
				mistakes++;
			j = j->next;
		}
		i = i->next;
	}
	return ((double)mistakes / (double)total_pairs);
}
