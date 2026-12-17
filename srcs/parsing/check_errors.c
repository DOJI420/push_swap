/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_errors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 11:55:39 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/16 08:58:44 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_split(char **split)
{
    int i;

    if (!split)
        return ;
    i = 0;
    while (split[i])
        free(split[i++]);
    free(split);
}

void	exit_error(t_list **a, char **split)
{
    if (split)
        free_split(split);
    if (a)
        ft_lstclear(a, free);
    ft_putendl_fd("Error", 2);
    exit(1);
}

bool	is_valid_nbr(char *str, long *res)
{
    int i;
    int sign;

    i = 0;
    sign = 1;
    *res = 0;
    if (str[i] =='-' || str[i] == '+')
    {
        if (str[i++] == '-')
            sign = -1;
    }
    if (!str[i])
        return (false);
    while (str[i])
    {
        if (!ft_isdigit(str[i]))
            return (false);
        *res = (*res * 10) + (str[i++] - '0');
        if ((*res * sign) > INT_MAX || (*res * sign) < INT_MIN )
            return (false);
    }
    *res *= sign;
    return (true);
}

bool	has_duplicate(t_list *a, int num)
{
    while (a)
    {
        if (VAL(a) == num)
            return (true);
        a = a->next;
    }
    return (false);
}
