/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 14:31:58 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/17 13:36:47 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	add_node(t_list **a, int num, char **split)
{
    int		*value;
    t_list	*new_node;

    value = malloc (sizeof(int));
    if (!value)
        exit_error(a, split);
    *value = num;
    new_node = ft_lstnew(value);
    if (!new_node)
    {
        free(value);
        exit_error(a, split);
    }
    ft_lstadd_back(a, new_node);
}

void	parse_args(int argc, char **argv, t_list **a)
{
    char **split;
    long num;
    int i;
    int j;

    i = 0;
    while (i < argc)
    {
        split = ft_split(argv[i], ' ');
        if (!split || !split[0])
            exit_error(a, split);
        j = 0;
        while (split[j])
        {
            if (!is_valid_nbr(split[j], &num) || has_duplicate(*a, (int)num))
                exit_error(a, split);
            add_node(a, (int)num, split);
			j++;
        }
        free(split);
		i++;
    }
}

int	get_strategy(char *arg)
{
	if (ft_strncmp(arg, "--simple", 9) == 0)
		return (SIMPLE);
	if (ft_strncmp(arg, "--medium", 9) == 0)
		return (MEDIUM);
	if (ft_strncmp(arg, "--complex", 9) == 0)
		return (COMPLEX);
	if (ft_strncmp(arg, "--adaptive", 11) == 0)
		return (ADAPTIVE);
	return (0);
}