/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:24:42 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/17 13:38:10 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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

double	compute_disorder(t_list *stack)
{
    t_list *curr;
    t_list *comp;
    double mistakes;
    double total_pairs;

    if (!stack || !stack->next)
        return (0.0);
    mistakes = 0;
    total_pairs = 0;
    curr = stack;
    while (curr->next)
    {
        comp = curr->next;
        while (comp)
        {
            if (VAL(curr) > VAL(comp))
                mistakes++;
            total_pairs++;
            comp = comp->next;
        }
        curr= curr->next;
    }
    return ((mistakes * 10000) / total_pairs);
}

int	VAL(t_list *node)
{
	return (*(int *)node->content);
}
