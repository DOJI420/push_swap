/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 15:06:21 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/19 16:42:30 by yibn-yah         ###   ########.fr       */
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

void	sort_three(t_list **a, t_bench *bench)
{
	t_list	*max_node;

	if (ft_lstsize(*a) < 2)
		return ;
	if (ft_lstsize(*a) == 2)
	{
		if (val(*a) > val((*a)->next))
			sa(a, bench);
		return ;
	}
	max_node = find_max(*a);
	if (*a == max_node)
		ra(a, bench);
	else if ((*a)->next == max_node)
		rra(a, bench);
	if (val(*a) > val((*a)->next))
		sa(a, bench);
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
