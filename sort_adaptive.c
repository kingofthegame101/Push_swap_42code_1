/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_adaptive.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kitang <kitang@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 11:30:30 by kitang            #+#    #+#             */
/*   Updated: 2026/11/30 14:19:02 by kitang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_adaptive(t_stack *a, t_stack *b, t_bench *bench)
{
	double	disorder;

	if (!a || a->size <= 1)
		return ;
	disorder = compute_disorder(a);
	if (bench)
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
