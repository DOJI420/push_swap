/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checking_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 23:49:28 by yibn-yah          #+#    #+#             */
/*   Updated: 2027/01/01 01:10:39 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

static void	add_op(t_list **ops, char *op_line)
{
	char	*line;
	t_list	*new_node;
	int		i;

	i = 0;
	line = malloc (ft_strlen(op_line) + 1);
	if (!line)
		exit_error(ops, NULL);
	while (op_line[i] != '\0')
	{
		line[i] = op_line[i];
		i++;
	}
	line[i] = '\0';
	new_node = ft_lstnew(line);
	if (!new_node)
	{
		free(line);
		exit_error(ops, NULL);
	}
	ft_lstadd_back(ops, new_node);
}

static int	add_push_swap(t_list **a, t_list **b, t_list *ops)
{
	if (ft_strncmp(ops->content, "pa\n", 3) == 0)
		pa_bonus(a, b);
	else if (ft_strncmp(ops->content, "pb\n", 3) == 0)
		pb_bonus(a, b);
	else if (ft_strncmp(ops->content, "sa\n", 3) == 0)
		sa_bonus(a);
	else if (ft_strncmp(ops->content, "sb\n", 3) == 0)
		sb_bonus(b);
	else if (ft_strncmp(ops->content, "ss\n", 3) == 0)
		ss_bonus(a, b);
	else
		return (0);
	return (1);
}

static int	add_rotate(t_list **a, t_list **b, t_list *ops)
{
	if (ft_strncmp(ops->content, "ra\n", 3) == 0)
		ra_bonus(a);
	else if (ft_strncmp(ops->content, "rb\n", 3) == 0)
		rb_bonus(b);
	else if (ft_strncmp(ops->content, "rr\n", 3) == 0)
		rr_bonus(a, b);
	else if (ft_strncmp(ops->content, "rra\n", 4) == 0)
		rra_bonus(a);
	else if (ft_strncmp(ops->content, "rrb\n", 4) == 0)
		rrb_bonus(b);
	else if (ft_strncmp(ops->content, "rrr\n", 4) == 0)
		rrr_bonus(a, b);
	else
		return (0);
	return (1);
}

static void	exe_ops(t_list **ops, t_list **a, t_list **b)
{
	t_list	*temp;

	temp = *ops;
	while (temp)
	{
		if (add_push_swap(a, b, temp) == 0)
		{
			if (add_rotate(a, b, temp) == 0)
			{
				ft_putstr_fd("Error\n", 2);
				ft_lstclear(a, free);
				ft_lstclear(b, free);
				ft_lstclear(ops, free);
				exit(1);
			}
		}
		temp = temp->next;
	}
}

void	check(t_list **a, t_list **b)
{
	char	*op_line;
	t_list	*ops;

	ops = NULL;
	op_line = get_next_line(0);
	while (op_line)
	{
		add_op(&ops, op_line);
		free(op_line);
		op_line = get_next_line(0);
	}
	exe_ops(&ops, a, b);
	ft_lstclear(&ops, free);
}
