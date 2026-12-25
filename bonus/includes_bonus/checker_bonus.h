/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 19:34:29 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/22 09:29:43 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHECKER_BONUS_H
# define CHECKER_BONUS_H

# include "push_swap.h"
# include "get_next_line_bonus.h"

void		pa_bonus(t_list **a, t_list **b);
void		pb_bonus(t_list **a, t_list **b);
void		rra_bonus(t_list **a);
void		rrb_bonus(t_list **b);
void		rrr_bonus(t_list **a, t_list **b);
void		ra_bonus(t_list **a);
void		rb_bonus(t_list **b);
void		rr_bonus(t_list **a, t_list **b);
void		sa_bonus(t_list **a);
void		sb_bonus(t_list **b);
void		ss_bonus(t_list **a, t_list **b);

void		free_split(char **split);
bool		is_valid_nbr(char *str, long *res);
bool		has_duplicates(t_list *a, int num);
bool		is_sorted(t_list *stack);
void		exit_error(t_list **a, char **split);

void		parse_args(int argc, char **argv, t_list **a);

int			val(t_list *node);

void		check(t_list **a, t_list **b);

#endif