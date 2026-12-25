/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_errors_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 21:19:57 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/12/21 10:53:00 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

void	free_split(char **split)
{
	int	i;

	if (!split)
		return ;
	i = 0;
	while (split[i])
		free(split[i++]);
	free(split);
}

bool	is_valid_nbr(char *str, long *res)
{
	int	i;
	int	sign;

	i = 0;
	sign = 1;
	*res = 0;
	if (str[i] == '-' || str[i] == '+')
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
		if ((*res * sign) > INT_MAX || (*res * sign) < INT_MIN)
			return (false);
	}
	*res *= sign;
	return (true);
}

bool	has_duplicate(t_list *a, int num)
{
	while (a)
	{
		if (val(a) == num)
			return (true);
		a = a->next;
	}
	return (false);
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
