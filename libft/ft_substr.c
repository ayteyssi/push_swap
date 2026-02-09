/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 13:57:23 by ayteyssi          #+#    #+#             */
/*   Updated: 2025/11/20 14:19:57 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	unsigned int	i;
	char			*result;

	if (start > ft_strlen(s))
		return (ft_calloc(1, 1));
	if (len < ft_strlen(&s[start]))
		result = ft_calloc(sizeof(char), len + 1);
	else
		result = ft_calloc(sizeof(char), ft_strlen(&s[start]) + 1);
	if (result == NULL)
		return (NULL);
	i = 0;
	while (i < len && s[i + start])
	{
		result[i] = s[i + start];
		i++;
	}
	return (result);
}
