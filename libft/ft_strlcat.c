/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 16:58:13 by ayteyssi          #+#    #+#             */
/*   Updated: 2025/11/20 14:24:34 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	i;
	size_t	j;
	size_t	dst_base_len;

	dst_base_len = ft_strlen(dst);
	if (dst_base_len >= size)
		return (size + ft_strlen(src));
	j = dst_base_len;
	i = 0;
	while (src[i] && i + dst_base_len + 1 < size)
	{
		dst[j + i] = src[i];
		i++;
	}
	dst[j + i] = 0;
	return (dst_base_len + ft_strlen(src));
}
