/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putunsigned.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmoujahi <nmoujahi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 09:59:50 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/11/26 10:11:38 by nmoujahi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_putunsigned(unsigned int n)
{
	int	count;
	int	res;

	count = 0;
	if (n >= 10)
	{
		count += ft_putunsigned(n / 10);
	}
	res = ft_putchar((n % 10) + '0');
	if (res == -1)
		return (-1);
	count += res;
	return (count);
}
