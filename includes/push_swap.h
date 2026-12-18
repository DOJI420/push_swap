/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 13:58:51 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/18 14:06:48 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "../libft/libft.h"
# include <stdbool.h>

# define SIMPLE 1
# define MEDIUM 2
# define COMPLEX 3
# define ADAPTIVE 4
# define BENCH 5

typedef struct{
	int	ra;
	int	rb;
	int	rr;
	int	pa;
	int pb;
	int	sa;
	int	sb;
	int	ss;
	int	rra;
	int	rrb;
	int	rrr;
	int	total_ops;
}t_bench;

// parsing------------------------------------------
void		exit_error(t_list **a, char **split);
bool		is_valid_nbr(char *str, long *res);
bool		has_duplicate(t_list *a, int num);
void		parse_args(int ac, char **av, t_list **a);
int			get_strategy(char *arg);

// operations---------------------------------------
void		sa(t_list **a);
void		sb(t_list **b);
void		ss(t_list **a, t_list **b);
void		pa(t_list **a, t_list **b);
void		pb(t_list **a, t_list **b);
void		ra(t_list **a);
void		rb(t_list **b);
void		rr(t_list **a, t_list **b);
void		rra(t_list **a);
void		rrb(t_list **b);
void		rrr(t_list **a, t_list **b);

// stack utils--------------------------------------
bool		is_sorted(t_list *stack);
t_list		*find_min(t_list *stack);
t_list		*find_max(t_list *stack);
double		compute_disorder(t_list *stack);

// sort_utils--------------------------------------------
int			get_pos(t_list *stack, t_list *target);
int			VAL(t_list *node);
int			assign_ranks(t_list	*stack);
void		sorting_flags(t_list **a, t_list **b, int strategy);
int			pick_strategy(char **argv, int *start, int *bench);

// sort_functions----------------------------------
void		complex_sort(t_list **a, t_list **b);
void		simple_sort(t_list **a, t_list **b);
void		medium_sort(t_list **a, t_list **b);
void		adaptive_sort(t_list **a, t_list **b, float disorder);
void		sort_three(t_list **a);

// for debugging
void		printf_stack(t_list *a, t_list *b);

void	print_bench(int start);

#endif
