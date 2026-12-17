/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 09:57:44 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/17 18:34:07 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	ft_sqrt(int n)
{
	int	i;

	i = 1;
	while (i * i <= n)
		i++;
	return (i - 1);
}

static void	push_chunks(t_list **a, t_list **b, int size)
{
	int	chunk;
	int	limit;
	int	pushed;

	chunk = ft_sqrt(size);
	limit = chunk;
	pushed = 0;
	while (*a)
	{
		if ((*a)->rank < limit)
		{
			pb(a, b);
			pushed++;
			if (pushed == limit)
				limit += chunk;
		}
		else
			ra(a);
	}
}

static void	pull_back(t_list **a, t_list **b, int size)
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
				rb(b);
		else
			while ((*b)->rank != size - 1)
				rrb(b);
		pa(a, b);
		size--;
	}
}

void	medium_sort(t_list **a, t_list **b)
{
	int	size;

	size = ft_lstsize(*a);
	if (size < 2)
		return ;
	assign_ranks(*a);
	push_chunks(a, b, size);
	pull_back(a, b, size);
}

