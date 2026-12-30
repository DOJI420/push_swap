/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 09:57:44 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/26 14:06:52 by yibn-yah         ###   ########.fr       */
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

static int	find_max_rank(t_list *a)
{
	int	max;

	max = a->rank;
	while (a)
	{
		if (a->rank > max)
			max = a->rank;
		a = a->next;
	}
	return (max);
}

static void	push_chunks(t_list **a, t_list **b, int size, t_bench *bench)
{
	int	chunks;
	int	limit;
	int	pushed;

	chunks = sqrt_calc(size);
	limit = chunks;
	pushed = 0;
	while (ft_lstsize(*a) > 3)
	{
		if ((*a)->rank < limit && (*a)->rank < size - 3)
		{
			pb(a, b, bench);
			if ((*b)->rank < limit - (chunks / 2))
				rb(b, bench);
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
	int		target;

	while (size > 0)
	{
		target = find_max_rank(*b);
		tmp = *b;
		pos = 0;
		while (tmp && tmp->rank != target)
		{
			tmp = tmp->next;
			pos++;
		}
		if (pos <= size / 2)
			while ((*b)->rank != target)
				rb(b, bench);
		else
			while ((*b)->rank != target)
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
	assign_ranks(*a);
	push_chunks(a, b, size, bench);
	if (ft_lstsize(*a) > 0 && ft_lstsize(*a) <= 3)
		sort_three(a, bench);
	pull_back(a, b, size - ft_lstsize(*a), bench);
}
