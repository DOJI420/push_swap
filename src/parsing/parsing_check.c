/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_check.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 15:17:48 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/10 16:48:38 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "libft.h"

int	parsing_error(stack *a)
{
	ft_putstr_fd("Error", 2);
	free_stack(a);
	return (1);
}

int	duplicate_detection(stack *a)
{
	t_node	*curr = a->top;
	t_node	*runner;

	while (curr != NULL)
	{
		runner = curr->next;
		while (runner != NULL)
		{
			if (curr->value == runner->value)
			{
				ft_putstr_fd("Error", 2);
				free_stack(a);
				return (1);
			}
			runner = runner->next;
		}
		curr = curr->next;
	}
	return (0);
}

int	check_arguments(int argc, char **argv, stack *a)
{
	int	num;

	if (!ft_atoi(argv[argc], &num))
	{
		ft_putstr_fd("Error", 2);
		free_stack(a);
		return (1);
	}
	push_into_stack(a, num);
	return (0);
}
