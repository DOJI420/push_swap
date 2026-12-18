/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:18:45 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/18 14:22:19 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void rotate(t_list **stack)
{
    t_list *first;
    t_list *last;

    if (!stack || !*stack || !(*stack)->next)
        return ;
    first = *stack;
    last = ft_lstlast(*stack);
    *stack = first->next;
    last->next = first;
    first->next = NULL;
}

void	ra(t_list **a, t_bench *bench)
{
	if (!a || !*a || !(*a)->next)
		return ;
	rotate(a);
	ft_putstr_fd("ra\n", 1);
	if (bench != NULL)
	{
		bench->ra++;
		bench->total_ops++;
	}
}

void	rb(t_list **b, t_bench *bench)
{
	if (!b || !*b || !(*b)->next)
		return ;
	rotate(b);
	ft_putstr_fd("rb\n", 1);
	if (bench != NULL)
	{
		bench->rb++;
		bench->total_ops++;
	}
}

void	rr(t_list **a, t_list **b, t_bench *bench)
{
    rotate(a);
    rotate(b);
    ft_printf("rr\n");
	if (bench != NULL)
	{
		bench->rr++;
		bench->total_ops++;
	}
}
