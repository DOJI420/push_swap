/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 13:39:21 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/10 16:38:12 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "libft.h"

void	push(stack *from, stack *into) //<---pa - pb
{
	t_node	*temp;

	if (from->top == NULL)
		return ;
	temp = from->top;
	from->top = from->top->next;
	temp->next = into->top;
	into->top = temp;
}