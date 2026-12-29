/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yibn-yah <yibn-yah@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/23 11:28:49 by nmoujahi          #+#    #+#             */
/*   Updated: 2026/12/29 19:26:40 by yibn-yah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static size_t	ft_count_words(char const *str, char c)
{
	size_t	count;
	size_t	i;

	count = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] != c)
		{
			count++;
			while (str[i] && str[i] != c)
				i++;
		}
		else
			i++;
	}
	return (count);
}

static char	*ft_make_words(const char *str, size_t start, size_t len)
{
	char	*word;
	size_t	i;

	word = malloc(len + 1);
	if (!word)
		return (NULL);
	i = 0;
	while (i < len)
	{
		word[i] = str[start + i];
		i++;
	}
	word[i] = '\0';
	return (word);
}

static int	ft_free_words(char **words, size_t count)
{
	size_t	i;

	i = 0;
	while (i < count)
	{
		free(words[i]);
		i++;
	}
	free(words);
	return (0);
}

static int	ft_fill_words(char **words, const char *str, char c)
{
	size_t	i;
	size_t	start;
	size_t	j;

	i = 0;
	j = 0;
	while (str[i])
	{
		if (str[i] == c)
			i++;
		else
		{
			start = i;
			while (str[i] && str[i] != c)
				i++;
			words[j] = ft_make_words(str, start, i - start);
			if (!words[j])
				return (ft_free_words(words, j));
			j++;
		}
	}
	words[j] = NULL;
	return (1);
}

char	**ft_split(const char *str, char c)
{
	char	**words;

	if (!str)
		return (NULL);
	words = malloc((ft_count_words(str, c) + 1) * sizeof(char *));
	if (!words)
		return (NULL);
	if (!ft_fill_words(words, str, c))
		return (NULL);
	return (words);
}
