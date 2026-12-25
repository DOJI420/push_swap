/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rev_rotate_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:44:45 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/19 22:03:57 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

static void	rev_rorate_bonus(t_list **stack)
{
	t_list	*last;
	t_list	*before_last;

	if (!stack || !*stack || !(*stack)->next)
		return ;
	before_last = *stack;
	while (before_last->next->next)
		before_last = before_last->next;
	last = before_last->next;
	before_last->next = NULL;
	last->next = *stack;
	*stack = last;
}

void	rra_bonus(t_list **a)
{
	if (!a || !*a || !(*a)->next)
		return ;
	rev_rorate_bonus(a);
}

void	rrb_bonus(t_list **b)
{
	if (!b || !*b || !(*b)->next)
		return ;
	rev_rorate_bonus(b);
}

void	rrr_bonus(t_list **a, t_list **b)
{
	rev_rorate_bonus(a);
	rev_rorate_bonus(b);
}
