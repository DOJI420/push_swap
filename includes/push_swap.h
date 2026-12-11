/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 13:34:32 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/10 15:19:26 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

typedef struct s_node
{
    int				value;
    struct s_node	*next;
} t_node;

typedef struct
{
    t_node			*top;
} stack;

#include <limits.h>
#include <stdlib.h>
#include <stdio.h>

void	push(stack *from, stack *into);
void	swap(stack *s);
void	double_swap(stack *a ,stack *b);
void	rotate(stack *s);
void	double_rotate(stack *a, stack *b);
void	reverse_rotate(stack *s);
void	double_reverse_rotate(stack *a, stack *b);

float	disorder(stack *s);

int		parsing_args(int argc, char **argv, stack *a);
int		parsing_error(stack *a);
int		duplicate_detection(stack *a);
int		check_arguments(int argc, char **argv, stack *a);
void	free_stack(stack *s);
int		check_arguments(int argc, char **argv, stack *a);
char	*push_into_stack(stack *s, int value);
void	free_stack(stack *s);


#endif