/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 14:22:32 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/20 15:06:49 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	check_start(int start, int argc)
{
	if (start >= argc)
	{
		ft_putstr_fd("Error\n", 2);
		exit(1);
	}
}

int	main(int argc, char **argv)
{
	t_list	*a;
	t_list	*b;
	t_bench	bench;
	t_var	var;

	a = NULL;
	b = NULL;
	ft_bzero(&bench, sizeof(t_bench));
	var.start = 1;
	var.benchmark = 0;
	if (argc < 2 || (argc == 2 && argv[1][0] == '\0'))
		return (0);
	var.strategy = pick_strategy(argv, &var.start, &var.benchmark);
	check_start(var.start, argc);
	parse_args(argc - var.start, argv + var.start, &a);
	var.disorder = compute_disorder(a);
	flag_sort(&a, &b, var.strategy, &bench);
	if (var.benchmark == 1)
		print_bench(&bench, var.strategy, var.disorder);
	ft_lstclear(&a, free);
	ft_lstclear(&b, free);
	return (0);
}
