/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 13:40:35 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/10 13:58:40 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	swap(stack *s) //<---sa - sb
{
	t_node	*first;
	t_node	*second;
	if (s->top == NULL)
		return ;
	first = s->top;
	if (first->next == NULL)
		return ;
	second = first->next;
	s->top = second;
	first->next = second->next;
	second->next = first;
}

void	double_swap(stack *a ,stack *b)  //<---ss
{
	swap(a);
	swap(b);
}
