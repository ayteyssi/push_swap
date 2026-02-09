/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 15:15:26 by ayteyssi          #+#    #+#             */
/*   Updated: 2025/11/11 15:35:52 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	const char	*str_src;
	char		*str_dest;

	str_src = src;
	str_dest = dest;
	while (n > 0)
	{
		n--;
		str_dest[n] = str_src[n];
	}
	return (dest);
}
