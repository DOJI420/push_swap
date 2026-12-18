/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:24:42 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/18 10:05:03 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	VAL(t_list *node)
{
	return (*(int *)node->content);
}

bool	is_sorted(t_list *stack)
{
    if (!stack)
        return (false);
    while (stack->next)
    {
        if (VAL(stack) > VAL(stack->next))
            return (false);
        stack = stack->next;
    }
    return (true);
}

t_list	*find_min(t_list *stack)
{
    t_list *min;
    if (!stack)
        return (NULL);
    min = stack;
    while (stack)
    {
        if (VAL(min) > VAL(stack))
            min = stack;
        stack = stack->next;
    }
    return (min);
}

t_list	*find_max(t_list *stack)
{
    t_list *max;
    if (!stack)
        return (NULL);
    max = stack;
    while (stack)
    {
        if (VAL(max) < VAL(stack))
            max = stack;
        stack = stack->next;
    }
    return (max);
}
