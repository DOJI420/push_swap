/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 15:06:21 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/26 15:06:02 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	move_min_to_top(t_list **a, t_bench *bench)
{
	t_list	*min;
	int		pos;
	int		size;

	min = find_min(*a);
	pos = get_pos(*a, min);
	size = ft_lstsize(*a);
	while (*a != min)
	{
		if (pos <= size / 2)
			ra(a, bench);
		else
			rra(a, bench);
	}
}

void	simple_sort(t_list **a, t_list **b, t_bench *bench)
{
	while (ft_lstsize(*a) > 3 && !is_sorted(*a))
	{
		move_min_to_top(a, bench);
		pb(a, b, bench);
	}
	if (!is_sorted(*a))
		sort_three(a, bench);
	while (*b)
		pa(a, b, bench);
}
