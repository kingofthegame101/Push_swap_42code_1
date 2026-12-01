/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_adaptive.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 11:30:30 by kitang            #+#    #+#             */
/*   Updated: 2026/12/01 10:59:50 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_adaptive(t_stack *a, t_stack *b, t_bench *bench)
{
	double	disorder;

	if (a == NULL || a->size <= 1)
		return ;
	disorder = compute_disorder(a);
	if (bench != NULL)
	{
		bench->strategy_name = "Adaptive";
		if (disorder < 0.2)
			bench->complexity = "O(n²)";
		else if (disorder < 0.5)
			bench->complexity = "O(n√n)";
		else
			bench->complexity = "O(n log n)";
	}
	if (disorder < 0.2)
		sort_simple(a, b, bench);
	else if (disorder < 0.5)
		sort_medium(a, b, bench);
	else
		sort_complex(a, b, bench);
}
