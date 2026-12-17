/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmoujahi <nmoujahi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 14:36:33 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/11/02 10:46:04 by nmoujahi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(const char *s1, const char *s2)
{
	char	*joined;
	size_t	i;
	size_t	j;

	if (!s1 || !s2)
		return (NULL);
	i = ft_strlen(s1);
	j = ft_strlen(s2);
	if (i > (size_t)-1 - j - 1)
		return (NULL);
	joined = malloc(i + j + 1);
	if (!joined)
		return (NULL);
	j = 0;
	while (s1[j])
	{
		joined[j] = s1[j];
		j++;
	}
	while (*s2)
	{
		joined[i++] = *s2++;
	}
	joined[i] = '\0';
	return (joined);
}
