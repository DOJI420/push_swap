/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 09:55:12 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/25 12:43:37 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push(t_list **from, t_list **into)
{
	t_list	*first;

	if (!from || !*from || !into)
		return ;
	first = *from;
	*from = first->next;
	first->next = *into;
	*into = first;
}

void	pa(t_list **a, t_list **b, t_bench *bench)
{
	if (!b || !*b)
		return ;
	push(b, a);
	ft_putstr_fd("pa\n", 1);
	bench->pa++;
	bench->total_ops++;
}

void	pb(t_list **a, t_list **b, t_bench *bench)
{
	if (!a || !*a)
		return ;
	push(a, b);
	ft_putstr_fd("pb\n", 1);
	bench->pb++;
	bench->total_ops++;
}
