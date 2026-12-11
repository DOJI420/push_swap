/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 16:27:07 by yibn-yah          #+#    #+#             */
/*   Updated: 2026/11/05 08:39:23 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_overflow(size_t res, int digit, int flag)
{
	size_t	limit;

	limit = INT_MAX;
	if (flag == -1)
		limit = (size_t)INT_MAX + 1;
	return (res > limit / 10
		|| (res == limit / 10 && (size_t)digit > limit % 10));
}

int	ft_atoi(const char *nptr, int *result)
{
	size_t	i;
	size_t	res;
	int		flag;

	i = 0;
	res = 0;
	flag = 1;
	while ((nptr[i] >= 9 && nptr[i] <= 13) || nptr[i] == 32)
		i++;
	if (nptr[i] == '-' || nptr[i] == '+')
	{
		if (nptr[i] == '-')
			flag = -1;
		i++;
	}
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		if (ft_overflow(res, nptr[i] - '0', flag))
			return (0);
		res = (res * 10) + (nptr[i] - '0');
		i++;
	}
	*result = (int)(res * flag);
	return (1);
}
