/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flag_parse.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 11:52:21 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/26 15:08:18 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_strategy(char *arg)
{
	if (ft_strncmp(arg, "--simple", 9) == 0)
		return (SIMPLE);
	if (ft_strncmp(arg, "--medium", 9) == 0)
		return (MEDIUM);
	if (ft_strncmp(arg, "--complex", 9) == 0)
		return (COMPLEX);
	if (ft_strncmp(arg, "--adaptive", 11) == 0)
		return (ADAPTIVE);
	if (ft_strncmp(arg, "--bench", 8) == 0)
		return (BENCH);
	return (0);
}

void	flag_sort(t_list **a, t_list **b, int strategy, t_bench *bench)
{
	double	disorder;

	disorder = compute_disorder(*a);
	if (disorder != 0.0)
	{
		if (strategy == SIMPLE)
			simple_sort(a, b, bench);
		else if (strategy == COMPLEX)
			complex_sort(a, b, bench);
		else if (strategy == MEDIUM)
			medium_sort(a, b, bench);
		else if (strategy == ADAPTIVE)
			adaptive_sort(a, b, disorder, bench);
	}
}

int	pick_strategy(char **argv, int *start, int *benchmark)
{
	int	strategy;
	int	option;
	int	i;

	i = 1;
	strategy = ADAPTIVE;
	while (argv[i] && argv[i][0] == '-' && argv[i][1] == '-')
	{
		option = get_strategy(argv[i]);
		if (option == 0)
		{
			ft_putstr_fd("Error\n", 2);
			exit(1);
		}
		if (option == BENCH)
			*benchmark = 1;
		else
			strategy = option;
		i++;
		(*start)++;
	}
	return (strategy);
}
