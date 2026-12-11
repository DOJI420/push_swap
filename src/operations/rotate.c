/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 13:41:21 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/10 13:58:44 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rotate(stack *s) //<---ra - rb
{
	t_node	*first;
	t_node	*last;

	if (s->top == NULL)
		return ;
	if (s->top->next == NULL)
		return ;
	first = s->top;
	last = s->top;
	while (last->next != NULL)
		last = last->next;
	last->next = first;
	s->top = first->next;
	first->next = NULL;
}

void	double_rotate(stack *a, stack *b)  //<---rr
{
	rotate(a);
	rotate(b);
}