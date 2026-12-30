/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 18:21:12 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/26 14:56:26 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_bit_count(t_list *stack)
{
	int		max_rank;
	int		bit_count;
	t_list	*temp;

	temp = stack;
	max_rank = 0;
	while (temp)
	{
		if (temp->rank > max_rank)
			max_rank = temp->rank;
		temp = temp->next;
	}
	bit_count = 0;
	while (max_rank > 0)
	{
		max_rank = max_rank / 2;
		bit_count++;
	}
	return (bit_count);
}

static void	empty_b(t_list **a, t_list **b, int next_div, t_bench *bench)
{
	int	i;
	int	size;

	size = ft_lstsize(*b);
	i = 0;
	while (i < size)
	{
		if (next_div > 0 && (((*b)->rank / next_div) % 2 == 0))
			rb(b, bench);
		else
			pa(a, b, bench);
		i++;
	}
}

static void	radix_pass(t_list **a, t_list **b, int divisor, t_bench *bench)
{
	int	size;

	size = ft_lstsize(*a);
	if (size <= 5 && *b == NULL)
	{
		while (ft_lstsize(*a) > 3)
		{
			while ((*a)->rank != (int)ft_lstsize(*b))
				ra(a, bench);
			pb(a, b, bench);
		}
		sort_three(a, bench);
		while (*b)
			pa(a, b, bench);
		return ;
	}
	while (size > 0)
	{
		if (((*a)->rank / divisor) % 2 == 0)
			pb(a, b, bench);
		else
			ra(a, bench);
		size--;
	}
}

void	complex_sort(t_list **a, t_list **b, t_bench *bench)
{
	int	bit_count;
	int	bit;
	int	divisor;

	divisor = 1;
	assign_ranks(*a);
	bit_count = get_bit_count(*a);
	bit = 0;
	while (bit < bit_count)
	{
		if (*b == NULL && compute_disorder(*a) == 0.0)
			return ;
		radix_pass(a, b, divisor, bench);
		if (bit == bit_count - 1)
			empty_b(a, b, 0, bench);
		else
			empty_b(a, b, divisor * 2, bench);
		divisor = divisor * 2;
		bit++;
	}
}
