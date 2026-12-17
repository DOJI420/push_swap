/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 14:22:32 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/17 18:35:26 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

void printf_stack(t_list *a, t_list *b)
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
	int		disorder;
	int		strategy;
	int		start;

	if (argc < 2 || (argc == 2 && argv[1][0] == '\0'))
		return (0);
	a = NULL;
	b = NULL;
	start = 1;
	strategy = SIMPLE;
	if (argv[1][0] == '-' && argv[1][1] == '-')
	{
		strategy = get_strategy(argv[1]);
		if (strategy == 0)
		{
			ft_putstr_fd("Error\n", 2);
			return (1);
		}
		if (argv[2] == NULL)
		{
			ft_putstr_fd("Error\n", 2);
			return (1);
		}
		start++;
	}
	if (start >= argc)
		return (0);
	parse_args(argc - start, argv + start, &a);
	disorder = compute_disorder(a);
	if (disorder != 0)
	{
		if (strategy == SIMPLE)
			simple_sort(&a, &b);
		else if (strategy == COMPLEX)
			complex_sort(&a, &b);
		else if (strategy == MEDIUM)
			medium_sort(&a, &b);
	}
	//printf_stack(a, b);
	ft_lstclear(&a, free);
	ft_lstclear(&b, free);
	return (0);
}
