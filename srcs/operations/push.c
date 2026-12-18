/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 09:55:12 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/18 14:22:06 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void push(t_list **stack, t_list **to_stack)
{
    t_list *first;

    if (!stack || !*stack || !to_stack)
        return ;
    first = *stack;
    *stack = first->next;
    first->next = *to_stack;
    *to_stack = first;
}

void pa(t_list **a, t_list **b, t_bench *bench)
{
    if (!b || !*b)
        return ;
    push(b, a);
    ft_putstr_fd("pa\n", 1);
	if (bench != NULL)
	{
		bench->pa++;
		bench->total_ops++;
	}
}

void pb(t_list **a, t_list **b, t_bench *bench)
{
    if (!a || !*a)
        return ;
    push(a, b);
    ft_putstr_fd("pb\n", 1);
	if (bench != NULL)
	{
		bench->pb++;
		bench->total_ops++;
	}
}