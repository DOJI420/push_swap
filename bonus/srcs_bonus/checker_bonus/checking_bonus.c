/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checking_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 23:49:28 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/21 10:37:04 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

static int	exe_push_swap(t_list **a, t_list **b, char *op_line)
{
	if (ft_strncmp(op_line, "pa\n", 3) == 0)
		pa_bonus(a, b);
	else if (ft_strncmp(op_line, "pb\n", 3) == 0)
		pb_bonus(a, b);
	else if (ft_strncmp(op_line, "sa\n", 3) == 0)
		sa_bonus(a);
	else if (ft_strncmp(op_line, "sb\n", 3) == 0)
		sb_bonus(b);
	else if (ft_strncmp(op_line, "ss\n", 3) == 0)
		ss_bonus(a, b);
	else
		return (0);
	return (1);
}

static int	exe_rotate(t_list **a, t_list **b, char *op_line)
{
	if (ft_strncmp(op_line, "ra\n", 3) == 0)
		ra_bonus(a);
	else if (ft_strncmp(op_line, "rb\n", 3) == 0)
		rb_bonus(b);
	else if (ft_strncmp(op_line, "rr\n", 3) == 0)
		rr_bonus(a, b);
	else if (ft_strncmp(op_line, "rra\n", 4) == 0)
		rra_bonus(a);
	else if (ft_strncmp(op_line, "rrb\n", 4) == 0)
		rrb_bonus(b);
	else if (ft_strncmp(op_line, "rrr\n", 4) == 0)
		rrr_bonus(a, b);
	else
		return (0);
	return (1);
}

void	check(t_list **a, t_list **b)
{
	char	*op_line;

	op_line = get_next_line(0);
	while (op_line)
	{
		if (exe_push_swap(a, b, op_line) == 0)
		{
			if (exe_rotate(a, b, op_line) == 0)
			{
				ft_putstr_fd("Error\n", 2);
				free(op_line);
				ft_lstclear(a, free);
				ft_lstclear(b, free);
				exit(1);
			}
		}
		free(op_line);
		op_line = get_next_line(0);
	}
}
