/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmoujahi <nmoujahi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/24 11:18:28 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/11/02 14:55:02 by nmoujahi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	ft_num_len(long n)
{
	size_t	len;

	len = 0;
	if (n <= 0)
		len++;
	while (n != 0)
	{
		n /= 10;
		len++;
	}
	return (len);
}

static void	ft_fill_nbr(char *str, long num, size_t len, size_t i)
{
	while (len > i)
	{
		str[--len] = '0' + num % 10;
		num /= 10;
	}
}

char	*ft_itoa(int n)
{
	size_t	len;
	long	num;
	char	*str;

	num = n;
	len = ft_num_len(num);
	str = malloc(len + 1);
	if (!str)
		return (NULL);
	str[len] = '\0';
	if (num < 0)
	{
		str[0] = '-';
		num = -num ;
	}
	if (num == 0)
	{
		str[0] = '0';
		return (str);
	}
	ft_fill_nbr(str, num, len, !(n > 0));
	return (str);
}
