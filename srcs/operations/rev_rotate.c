/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rev_rotate.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:44:45 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/18 14:21:54 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rev_rorate(t_list **stack)
{
    t_list *last;
    t_list *before_last;

    if (!stack || !*stack || !(*stack)->next)
        return ;
    before_last = *stack;
    while (before_last->next->next)
        before_last = before_last->next;
    last = before_last->next;
    before_last->next = NULL;
    last->next = *stack;
    *stack = last;
}

void rra(t_list **a, t_bench *bench)
{
	if (!a || !*a || !(*a)->next)
		return ;
    rev_rorate(a);
    ft_putstr_fd("rra\n", 1);
	if (bench != NULL)
	{
		bench->rra++;
		bench->total_ops++;
	}
}

void rrb(t_list **b, t_bench *bench)
{
	if (!b || !*b || !(*b)->next)
		return ;
    rev_rorate(b);
    ft_putstr_fd("rrb\n", 1);
	if (bench != NULL)
	{
		bench->rrb++;
		bench->total_ops++;
	}
}

void rrr(t_list **a, t_list **b, t_bench *bench)
{
    rev_rorate(a);
    rev_rorate(b);
    ft_printf("rrr\n");
	if (bench != NULL)
	{
		bench->rrr++;
		bench->total_ops++;
	}
}
