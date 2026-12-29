/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 14:16:30 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/26 15:06:09 by yibn-yah         ###   ########.fr       */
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

void	sort_three(t_list **a, t_bench *bench)
{
	t_list	*max_node;

	if (ft_lstsize(*a) < 2)
		return ;
	if (ft_lstsize(*a) == 2)
	{
		if (val(*a) > val((*a)->next))
			sa(a, bench);
		return ;
	}
	max_node = find_max(*a);
	if (*a == max_node)
		ra(a, bench);
	else if ((*a)->next == max_node)
		rra(a, bench);
	if (val(*a) > val((*a)->next))
		sa(a, bench);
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
