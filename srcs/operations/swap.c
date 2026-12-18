/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 16:37:57 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/18 14:21:25 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void swap(t_list **stack)
{
    t_list *first;
    t_list *second;

    if (!stack || !*stack || !(*stack)->next)
        return ;
    first = *stack;
    second = first->next;
    first->next = second->next;
    second->next = first;
    *stack = second;
}
void	sa(t_list **a, t_bench *bench)
{
	if (!a || !*a || !(*a)->next)
		return ;
	swap(a);
	ft_putstr_fd("sa\n", 1);
	if (bench != NULL)
	{
		bench->sa++;
		bench->total_ops++;
	}
}

void	sb(t_list **b, t_bench *bench)
{
	if (!b || !*b || !(*b)->next)
		return ;
	swap(b);
	ft_putstr_fd("sb\n", 1);
	if (bench != NULL)
	{
		bench->sb++;
		bench->total_ops++;
	}
}

void ss(t_list **a, t_list **b, t_bench *bench)
{
    swap(a);
    swap(b);
    ft_printf("ss\n");
	if (bench != NULL)
	{
		bench->ss++;
		bench->total_ops++;
	}
}