/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 16:37:57 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/19 22:04:20 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

static void	swap_bonus(t_list **stack)
{
	t_list	*first;
	t_list	*second;

	if (!stack || !*stack || !(*stack)->next)
		return ;
	first = *stack;
	second = first->next;
	first->next = second->next;
	second->next = first;
	*stack = second;
}

void	sa_bonus(t_list **a)
{
	if (!a || !*a || !(*a)->next)
		return ;
	swap_bonus(a);
}

void	sb_bonus(t_list **b)
{
	if (!b || !*b || !(*b)->next)
		return ;
	swap_bonus(b);
}

void	ss_bonus(t_list **a, t_list **b)
{
	swap_bonus(a);
	swap_bonus(b);
}
