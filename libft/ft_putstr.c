/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmoujahi <nmoujahi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 16:09:38 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/11/26 10:11:17 by nmoujahi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_putstr(char *str)
{
	int	count;
	int	res;

	if (!str)
		str = "(null)";
	count = 0;
	while (str[count])
	{
		res = ft_putchar(str[count]);
		if (res == -1)
			return (-1);
		count += res;
	}
	return (count);
}
