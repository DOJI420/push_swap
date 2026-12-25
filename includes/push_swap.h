/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 13:58:51 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/25 12:44:06 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "libft.h"
# include <stdbool.h>

# define SIMPLE 1
# define MEDIUM 2
# define COMPLEX 3
# define ADAPTIVE 4
# define BENCH 5

typedef struct s_bench
{
	int		ra;
	int		rb;
	int		rr;
	int		pa;
	int		pb;
	int		sa;
	int		sb;
	int		ss;
	int		rra;
	int		rrb;
	int		rrr;
	int		total_ops;
}	t_bench;

typedef struct s_var
{
	int		strategy;
	int		start;
	int		benchmark;
	double	disorder;
}	t_var;

void		exit_error(t_list **a, char **split);
bool		is_valid_nbr(char *str, long *res);
bool		has_duplicate(t_list *a, int num);
void		parse_args(int ac, char **av, t_list **a);
int			get_strategy(char *arg);

void		sa(t_list **a, t_bench *bench);
void		sb(t_list **b, t_bench *bench);
void		ss(t_list **a, t_list **b, t_bench *bench);
void		pa(t_list **a, t_list **b, t_bench *bench);
void		pb(t_list **a, t_list **b, t_bench *bench);
void		ra(t_list **a, t_bench *bench);
void		rb(t_list **b, t_bench *bench);
void		rr(t_list **a, t_list **b, t_bench *bench);
void		rra(t_list **a, t_bench *bench);
void		rrb(t_list **b, t_bench *bench);
void		rrr(t_list **a, t_list **b, t_bench *bench);

bool		is_sorted(t_list *stack);
t_list		*find_min(t_list *stack);
t_list		*find_max(t_list *stack);
double		compute_disorder(t_list *stack);
void		free_split(char **split);

int			get_pos(t_list *stack, t_list *target);
int			val(t_list *node);
void		assign_ranks(t_list	*stack);
void		assign_ranks(t_list	*stack);
void		flag_sort(t_list **a, t_list **b, int strategy, t_bench *bench);
int			pick_strategy(char **argv, int *start, int *bench);

void		complex_sort(t_list **a, t_list **b, t_bench *bench);
void		simple_sort(t_list **a, t_list **b, t_bench *bench);
void		medium_sort(t_list **a, t_list **b, t_bench *bench);
void		adaptive_sort(t_list **a, t_list **b, double disorder,
				t_bench *bench);
void		sort_three(t_list **a, t_bench *bench);

void		print_bench(t_bench *bench, int strategy, double disorder);

#endif
