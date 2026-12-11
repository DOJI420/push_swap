/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_args.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 14:10:49 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/10 14:12:47 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	parsing_args(int argc, char **argv, stack *a)
{
	int	i;

	while (argc > 1)
	{
		argc--;
		i = 0;
		if (argv[argc][i] == '-' || argv[argc][i] == '+')
			i++;
		if (argv[argc][i] == '\0')
			return(parsing_error(a));
		while (argv[argc][i] >= '0' && argv[argc][i] <= '9')
			i++;
		if (argv[argc][i] != '\0')
			return(parsing_error(a));
		if (check_arguments(argc, argv, a))
			return (1);
		if (duplicate_detection(a))
			return (1);
	}
	return (0);
}

char	*push_into_stack(stack *s, int value)
{
    t_node  *new_node;

    new_node = malloc(sizeof(t_node));
    if (!new_node)
        return (NULL);
    new_node->value = value;
    new_node->next = s->top; // Point new node to the current top
    s->top = new_node;       // Update top to be the new node
	return (NULL);
}

void	free_stack(stack *s)
{
	t_node	*temp;

	while (s->top != NULL)
	{
		temp = s->top;
		s->top = s->top->next;
		free(temp);
	}
}
