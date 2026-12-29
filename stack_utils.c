/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:24:42 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/19 16:43:59 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	val(t_list *node)
{
	return (*(int *)node->content);
}

bool	is_sorted(t_list *stack)
{
	if (!stack)
		return (false);
	while (stack->next)
	{
		if (val(stack) > val(stack->next))
			return (false);
		stack = stack->next;
	}
	return (true);
}

t_list	*find_min(t_list *stack)
{
	t_list	*min;

	if (!stack)
		return (NULL);
	min = stack;
	while (stack)
	{
		if (val(min) > val(stack))
			min = stack;
		stack = stack->next;
	}
	return (min);
}

t_list	*find_max(t_list *stack)
{
	t_list	*max;

	if (!stack)
		return (NULL);
	max = stack;
	while (stack)
	{
		if (val(max) < val(stack))
			max = stack;
		stack = stack->next;
	}
	return (max);
}
