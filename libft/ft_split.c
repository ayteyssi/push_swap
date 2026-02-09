/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 10:28:17 by ayteyssi          #+#    #+#             */
/*   Updated: 2025/11/20 13:16:29 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char	*ft_strndup(const char *s, int n)
{
	int		i;
	char	*dup;

	i = 0;
	dup = ft_calloc(sizeof(char), n + 1);
	if (dup == NULL)
		return (NULL);
	while (s[i] && i < n)
	{
		dup[i] = s[i];
		i++;
	}
	return (dup);
}

static int	next_sep(char const *s, char sep)
{
	int	i;

	i = 0;
	while (s[i] != sep && s[i])
		i++;
	return (i);
}

static int	count_strs(char const *s, char sep)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (s[i])
	{
		if (s[i] != sep && (i == 0 || s[i - 1] == sep))
			count++;
		i++;
	}
	return (count);
}

static char	**free_strs(char **strs, int y)
{
	y--;
	while (y >= 0)
	{
		free(strs[y]);
		y--;
	}
	free(strs);
	return (NULL);
}

char	**ft_split(char const *s, char c)
{
	int		i;
	int		y;
	char	**strs;

	strs = malloc(sizeof(char *) * (count_strs(s, c) + 1));
	if (strs == NULL)
		return (NULL);
	i = 0;
	y = 0;
	while (s[i])
	{
		if (s[i] != c)
		{
			strs[y] = ft_strndup(&s[i], next_sep(&s[i], c));
			if (strs[y] == NULL)
				return (free_strs(strs, y));
			y++;
			i += next_sep(&s[i], c) - 1;
		}
		i++;
	}
	strs[y] = NULL;
	return (strs);
}
