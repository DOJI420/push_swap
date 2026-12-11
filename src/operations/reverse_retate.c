/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_retate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 13:41:52 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/10 13:58:49 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	reverse_rotate(stack *s) //<---rra - rrb
{
	t_node *first;
	t_node *last;

	if (s->top == NULL)
		return ;
	if (s->top->next == NULL)
		return ;
	first = s->top;
	last = s->top;
	while (last->next->next != NULL)
		last = last->next;
	last->next->next = first;
	s->top = last->next;
	last->next = NULL;
}

void	double_reverse_rotate(stack *a, stack *b) //<---rrr
{
	reverse_rotate(a);
	reverse_rotate(b);
}