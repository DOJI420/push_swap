/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 09:57:44 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/17 18:26:33 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	calc_chunk_count(int size)
{
	int	count;

	if (size <= 0)
		return (0);
	count = 1;
	while (count * count <= size)
	{
		if (count * count == size)
			return (count);
		count++;
	}
	return (count);
}

static void	push_back_chunks(t_list **a, t_list **b, int size)
{
	t_list	*node;
	int		pos;
	int		i;
	int		remaining;

	remaining = size;
	while (remaining > 0)
	{
		node = *b;
		pos = 0;
		i = 0;
		while (node && node->rank != remaining - 1)
		{
			node = node->next;
			pos++;
		}
		if (pos <= ft_lstsize(*b) / 2)
		{
			while (pos-- > 0)
				rb(b);
		}
		else
		{
			i = ft_lstsize(*b) - pos;
			while (i-- > 0)
				rrb(b);
		}
		pa(a, b);
		remaining--;
	}
}

void	medium_sort(t_list **a, t_list **b)
{
	int	size;
	int	chunk_count;
	int	chunk_size;
	int	start;
	int	end;
	int	i;
	int	remaining;
	int	rem_temp;
	

	assign_ranks(*a);
	size = ft_lstsize(*a);
	chunk_count = calc_chunk_count(size);
	chunk_size = (size + chunk_count - 1) / chunk_count;
	start = 0;
	end = chunk_size;
	remaining = size;
	
	while (start < size)
	{
		i = 0;
		rem_temp = remaining;
		while (i < rem_temp)
		{
			if ((*a)->rank >= start && (*a)->rank < end)
			{
				if ((*a)->rank >= (end + start) / 2)
				{
					pb(a, b);
					rb(b);
				}
				else
					pb(a, b);
				remaining--;
			}
			else
				ra(a);
			i++;
		}
		start = end;
		end = end + chunk_size;
	}
	printf_stack(*a, *b);
	push_back_chunks(a, b, size);
}
//-------------------------------------------------------------------------------

static void	find_pos(t_node *t, int *top_rank, int *pos, t_stack *b)
{
	*top_rank = b->size - 1;
	*pos = 0;
	t = b->top;
	while (t && t->rank != *top_rank)
	{
		(*pos)++;
		t = t->next;
	}
}

static void	phase_2(t_stack *a, t_stack *b, t_ops_count *count_operations)
{
	int		top_rank;
	int		pos;
	t_node	*t;

	t = b->top;
	find_pos(t, &top_rank, &pos, b);
	while (b->size > 0)
	{
		if (b->top->rank == top_rank)
		{
			pa(a, b, count_operations);
			find_pos(t, &top_rank, &pos, b);
		}
		else
		{
			if (pos > b->size / 2)
				rrb(b, count_operations);
			else
				rb(b, count_operations);
		}
	}
}

static void	phase_1(t_stack *a, t_stack *b, t_ops_count *ops_count)
{
	int		limit;
	int		chunk_size;
	t_node	*t;

	chunk_size = ft_calculate_sqrt(a->size);
	limit = chunk_size;
	while (a->size > 0)
	{
		t = a->top;
		if (t->rank < limit)
			pb(a, b, ops_count);
		else
			ra(a, ops_count);
		if (t->rank < limit - chunk_size / 2)
			rb(b, ops_count);
		if (b->size >= limit)
			limit += chunk_size;
	}
}

void	medium_chunk_based(t_stack *a, t_stack *b, t_ops_count *ops_count)
{
	if (a->size < 2)
		return ;
	else if (a->size <= 5)
		sort_under_six(a, b, ops_count);
	else
	{
		phase_1(a, b, ops_count);
		phase_2(a, b, ops_count);
	}
}