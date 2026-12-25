/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putpointer.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmoujahi <nmoujahi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 10:57:54 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/11/26 09:57:51 by nmoujahi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_putpointer(void *ptr)
{
	int				count;
	int				res;
	unsigned long	adress;

	count = 0;
	if (!ptr)
	{
		count += ft_putstr("(nil)");
		return (count);
	}
	adress = (unsigned long) ptr;
	res = ft_putstr("0x");
	if (res == -1)
		return (-1);
	count += res;
	res = ft_puthex(adress, 'x');
	if (res == -1)
		return (-1);
	count += res;
	return (count);
}
