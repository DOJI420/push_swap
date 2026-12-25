/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmoujahi <nmoujahi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 11:46:49 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/11/30 10:39:52 by nmoujahi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	invalide_conversion(char c)
{
	if (ft_putchar('%') == -1 || ft_putchar(c) == -1)
		return (-1);
	return (2);
}

int	check_format(char c, va_list args)
{
	if (c == 'c')
		return (ft_putchar(va_arg(args, int)));
	else if (c == 's')
		return (ft_putstr(va_arg(args, char *)));
	else if (c == 'i' || c == 'd')
		return (ft_putnbr(va_arg(args, int)));
	else if (c == 'u')
		return (ft_putunsigned(va_arg(args, unsigned int)));
	else if (c == 'p')
		return (ft_putpointer(va_arg(args, void *)));
	else if (c == 'x' || c == 'X')
		return (ft_puthex(va_arg(args, unsigned int), c));
	else if (c == '%')
		return (ft_putchar(c));
	else
		return (invalide_conversion(c));
	return (0);
}

int	handle_specifier(const char *format, int *i, va_list args, int count)
{
	int	len;

	if (format[*i + 1] == '\0')
		return (-1);
	(*i)++;
	len = check_format(format[*i], args);
	if (len < 0 || count > INT_MAX - len)
		return (-1);
	return (len);
}

int	step_char(const char *format, int *i, va_list args, int count)
{
	int	len;

	if (format[*i] == '%')
	{
		len = handle_specifier(format, i, args, count);
		if (len == -1)
			return (-1);
		return (count + len);
	}
	if (ft_putchar(format[*i]) == -1)
		return (-1);
	return (count + 1);
}

int	ft_printf(const char *format, ...)
{
	int		i;
	int		count;
	va_list	args;

	i = 0;
	count = 0;
	if (!format)
		return (-1);
	va_start(args, format);
	while (format[i])
	{
		count = step_char(format, &i, args, count);
		if (count == -1)
			return (-1);
		i++;
	}
	va_end(args);
	return (count);
}
