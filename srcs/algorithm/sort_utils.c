/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 14:16:30 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/22 09:27:58 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	get_pos(t_list *stack, t_list *target)
{
	int	pos;

	pos = 0;
	while (stack)
	{
		if (stack == target)
			return (pos);
		pos++;
		stack = stack->next;
	}
	return (-1);
}

void	assign_ranks(t_list *stack)
{
	t_list	*cur;
	t_list	*other;
	int		rank;

	cur = stack;
	while (cur)
	{
		rank = 0;
		other = stack;
		while (other)
		{
			if (val(other) < val(cur))
				rank++;
			other = other->next;
		}
		cur->rank = rank;
		cur = cur->next;
	}
}
