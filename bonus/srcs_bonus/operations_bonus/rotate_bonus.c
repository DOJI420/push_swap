/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:18:45 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/19 22:04:10 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

static void	rotate_bonus(t_list **stack)
{
	t_list	*first;
	t_list	*last;

	if (!stack || !*stack || !(*stack)->next)
		return ;
	first = *stack;
	last = ft_lstlast(*stack);
	*stack = first->next;
	last->next = first;
	first->next = NULL;
}

void	ra_bonus(t_list **a)
{
	if (!a || !*a || !(*a)->next)
		return ;
	rotate_bonus(a);
}

void	rb_bonus(t_list **b)
{
	if (!b || !*b || !(*b)->next)
		return ;
	rotate_bonus(b);
}

void	rr_bonus(t_list **a, t_list **b)
{
	rotate_bonus(a);
	rotate_bonus(b);
}
