/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 22:15:58 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/20 01:13:52 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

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
