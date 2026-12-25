/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmoujahi <nmoujahi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/18 11:10:48 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/11/08 17:52:42 by nmoujahi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	check_overflow(long res, char digit, int sign)
{
	if (res > (9223372036854775807 - digit) / 10)
	{
		if (sign == 1)
			return (-1);
		else
			return (0);
	}
	return (1);
}

int	ft_atoi(const char *str)
{
	long	res;
	int		sign;

	sign = 1;
	res = 0;
	while (*str && ((*str >= 9 && *str <= 13) || *str == ' '))
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = -sign;
		str++;
	}
	while (*str && (ft_isdigit(*str)))
	{
		if (check_overflow(res, (*str - '0'), sign) == -1)
			return (-1);
		else if (check_overflow(res, (*str - '0'), sign) == 0)
			return (0);
		res = res * 10 + (*str - '0');
		str++;
	}
	return ((int)sign * res);
}
