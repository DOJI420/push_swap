/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 14:03:33 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/10 14:05:03 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

float	disorder(stack *s)
{
	int	mistakes = 0;
	int	pairs = 0;
	
	t_node	*curr = s->top;
	t_node	*runner;

	while (curr != NULL)
	{
		runner = curr->next;
		while (runner != NULL)
		{
			pairs++;
			if (curr->value > runner->value)
				mistakes++;
			runner = runner->next;
		}
		curr = curr->next;
	}
	if (pairs == 0)
		return (0.0f);
	return ((float)mistakes / pairs);
}
