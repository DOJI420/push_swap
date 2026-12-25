/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 09:57:44 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/25 12:43:24 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	sqrt_calc(int n)
{
	int	i;

	i = 1;
	while (i * i <= n)
		i++;
	return (i - 1);
}

static void	push_chunks(t_list **a, t_list **b, int size, t_bench *bench)
{
	int	chunks;
	int	limit;
	int	pushed;

	chunks = sqrt_calc(size);
	limit = chunks;
	pushed = 0;
	while (*a)
	{
		if ((*a)->rank < limit)
		{
			pb(a, b, bench);
			pushed++;
			if (pushed == limit)
				limit = limit + chunks;
		}
		else
			ra(a, bench);
	}
}

static void	pull_back(t_list **a, t_list **b, int size, t_bench *bench)
{
	t_list	*tmp;
	int		pos;

	while (size > 0)
	{
		tmp = *b;
		pos = 0;
		while (tmp && tmp->rank != size - 1)
		{
			tmp = tmp->next;
			pos++;
		}
		if (pos <= size / 2)
			while ((*b)->rank != size - 1)
				rb(b, bench);
		else
			while ((*b)->rank != size - 1)
				rrb(b, bench);
		pa(a, b, bench);
		size--;
	}
}

void	medium_sort(t_list **a, t_list **b, t_bench *bench)
{
	int	size;

	size = ft_lstsize(*a);
	if (size < 2)
		return ;
	if (size <= 3)
	{
		sort_three(a, bench);
		return ;
	}
	assign_ranks(*a);
	push_chunks(a, b, size, bench);
	pull_back(a, b, size, bench);
}
