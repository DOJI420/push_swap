/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 11:24:04 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/24 11:20:38 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_decimal(double disorder)
{
	int	scaled;
	int	number;
	int	decimal;

	scaled = disorder * 10000;
	number = scaled / 100;
	decimal = scaled % 100;
	ft_putnbr_fd(number, 2);
	ft_putchar_fd('.', 2);
	if (decimal < 10)
		ft_putchar_fd('0', 2);
	ft_putnbr_fd(decimal, 2);
	ft_putstr_fd("%\n", 2);
}

static void	print_flag(int strategy, double disorder)
{
	if (strategy == SIMPLE)
		ft_putstr_fd("Simple / O(n²)", 2);
	if (strategy == MEDIUM)
		ft_putstr_fd("Medium / O(n√n)", 2);
	if (strategy == COMPLEX)
		ft_putstr_fd("Complex / O(n log n)", 2);
	if (strategy == ADAPTIVE)
	{
		if (disorder < 0.2)
			ft_putstr_fd("Adaptive / O(n²)", 2);
		if (disorder >= 0.2 && disorder < 0.5)
			ft_putstr_fd("Adaptive / O(n√n)", 2);
		if (disorder >= 0.5)
			ft_putstr_fd("Adaptive / O(n log n)", 2);
	}
	ft_putchar_fd('\n', 2);
}

static void	print_ops(t_bench *bench)
{
	ft_putstr_fd("[bench] sa: ", 2);
	ft_putnbr_fd(bench->sa, 2);
	ft_putstr_fd("  sb: ", 2);
	ft_putnbr_fd(bench->sb, 2);
	ft_putstr_fd("  ss: ", 2);
	ft_putnbr_fd(bench->ss, 2);
	ft_putstr_fd("  pa: ", 2);
	ft_putnbr_fd(bench->pa, 2);
	ft_putstr_fd("  pb: ", 2);
	ft_putnbr_fd(bench->pb, 2);
	ft_putstr_fd("\n[bench] ra: ", 2);
	ft_putnbr_fd(bench->ra, 2);
	ft_putstr_fd("  rb: ", 2);
	ft_putnbr_fd(bench->rb, 2);
	ft_putstr_fd("  rr: ", 2);
	ft_putnbr_fd(bench->rr, 2);
	ft_putstr_fd("  rra: ", 2);
	ft_putnbr_fd(bench->rra, 2);
	ft_putstr_fd("  rrb: ", 2);
	ft_putnbr_fd(bench->rrb, 2);
	ft_putstr_fd("  rrr: ", 2);
	ft_putnbr_fd(bench->rrr, 2);
	ft_putchar_fd('\n', 2);
}

void	print_bench(t_bench *bench, int strategy, double disorder)
{
	if (!bench)
		return ;
	ft_putstr_fd("[bench] disorder:  ", 2);
	print_decimal(disorder);
	ft_putstr_fd("[bench] strategy:  ", 2);
	print_flag(strategy, disorder);
	ft_putstr_fd("[bench] total_ops:  ", 2);
	ft_putnbr_fd(bench->total_ops, 2);
	ft_putchar_fd('\n', 2);
	print_ops(bench);
}
