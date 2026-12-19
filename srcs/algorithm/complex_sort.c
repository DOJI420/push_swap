/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 18:21:12 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/19 13:28:13 by yibn-yah         ###   ########.fr       */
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

static void	radix_pass(t_list **a, t_list **b, int divisor, t_bench *bench)
{
	int	i;
	int	size;

	size = ft_lstsize(*a);
	i = 0;
	while (i < size)
	{
		if (((*a)->rank / divisor) % 2 == 0)
			pb(a, b, bench);
		else
			ra(a, bench);
		i++;
	}
	while (*b)
		pa(a, b, bench);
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
		radix_pass(a, b, divisor, bench);
		divisor = divisor * 2;
		bit++;
	}
}
