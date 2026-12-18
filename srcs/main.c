/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 14:22:32 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/18 14:07:58 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

void printf_stack(t_list *a, t_list *b) // <===== for debugg
{
    while (a || b)
    {
        if (a)
        {
            ft_printf("%d\t", VAL(a));
            a = a->next;
        }
        else
            ft_printf("\t");
        if (b)
        {
            ft_printf("%d\n", VAL(b));
            b = b->next;
        }
        else
            ft_printf("\n");
    }
    ft_printf("_\t_\n");
    ft_printf("a\tb\n");
}

int	main(int argc, char **argv)
{
	t_list	*a;
	t_list	*b;
	t_bench	bench;
	int		strategy;
	int		start;
	int		bench;

	a = NULL;
	b = NULL;
	start = 1;
	bench = 0;
	strategy = ADAPTIVE;
	ft_bzero(&bench, sizeof(t_bench));
	
	if (argc < 2 || (argc == 2 && argv[1][0] == '\0'))
		return (0);
	
	strategy = pick_strategy(argv, &start, &bench);
	
	if (start >= argc)
	{
		ft_putstr_fd("Error\n", 2);
		return (1);
	}
	parse_args(argc - start, argv + start, &a);
	sorting_flags(&a, &b, strategy);
	
	// if (bench == 1)
	// 	print_bench(start);
	ft_lstclear(&a, free);
	ft_lstclear(&b, free);
	return (0);
}
