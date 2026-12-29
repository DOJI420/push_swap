/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 09:55:12 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/19 22:03:48 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

static void	push_bonus(t_list **from, t_list **into)
{
	t_list	*first;

	if (!from || !*from || !into)
		return ;
	first = *from;
	*from = first->next;
	first->next = *into;
	*into = first;
}

void	pa_bonus(t_list **a, t_list **b)
{
	if (!b || !*b)
		return ;
	push_bonus(b, a);
}

void	pb_bonus(t_list **a, t_list **b)
{
	if (!a || !*a)
		return ;
	push_bonus(a, b);
}
