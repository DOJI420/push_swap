/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive_sort.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 09:06:48 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/19 16:42:10 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

double	compute_disorder(t_list *stack)
{
	t_list	*curr;
	t_list	*comp;
	double	mistakes;
	double	total_pairs;

	if (!stack || !stack->next)
		return (0.0);
	mistakes = 0;
	total_pairs = 0;
	curr = stack;
	while (curr->next)
	{
		comp = curr->next;
		while (comp)
		{
			if (val(curr) > val(comp))
				mistakes++;
			total_pairs++;
			comp = comp->next;
		}
		curr = curr->next;
	}
	return (mistakes / total_pairs);
}

void	adaptive_sort(t_list **a, t_list **b, float disorder, t_bench *bench)
{
	if (disorder < 0.2)
		simple_sort(a, b, bench);
	else if (disorder >= 0.2 && disorder < 0.5)
		medium_sort(a, b, bench);
	else if (disorder >= 0.5)
		complex_sort(a, b, bench);
}
