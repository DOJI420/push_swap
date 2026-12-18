/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 14:16:30 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/18 10:51:08 by yibn-yah         ###   ########.fr       */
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

static void	merge_halves(t_list **nodes, t_list **buffer, int start, int end)
{
	int	left;
	int right;
	int	out;
	int	middle;

	middle = (start + end) / 2;
	left = start;
	right = middle;
	out = start;
	while (left < middle || right < end)
	{
		if (right >= end
			|| (left < middle && VAL(nodes[left]) < VAL(nodes[right])))
			buffer[out++] = nodes[left++];
		else
			buffer[out++] = nodes[right++];
	}
	out = start;
	while (out < end)
	{
		nodes[out] = buffer[out];
		out++;
	}
}

static void	merge_sort(t_list **nodes, t_list **buffer, int start, int end)
{
	int	middle;

	if (end - start < 2)
		return ;
	middle = (start + end) / 2;
	merge_sort(nodes, buffer, start, middle);
	merge_sort(nodes, buffer, middle, end);
	merge_halves(nodes, buffer, start, end);
}

static t_list	**alloc_nodes(int size)
{
	t_list	**nodes;

	nodes = malloc(sizeof(t_list *) * size * 2);
	if (nodes == NULL)
	{
		ft_putstr_fd("Error\n", 2);
		exit(1);
	}
	return (nodes);
}

int	assign_ranks(t_list	*stack)
{
	t_list	**nodes;
	int		i;
	int		size;

	size = ft_lstsize(stack);
	nodes = alloc_nodes(size);
	i = 0;
	while (stack)
	{
		nodes[i] = stack;
		stack = stack->next;
		i++;
	}
	merge_sort(nodes, nodes + size, 0, size);
	i = 0;
	while (i < size)
	{
		nodes[i]->rank = i;
		i++;
	}
	free(nodes);
	return (0);
}