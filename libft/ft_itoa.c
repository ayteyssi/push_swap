/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 11:05:55 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/01/22 14:59:59 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	intlen(int nb)
{
	int			i;
	long int	nbr;

	i = 1;
	nbr = nb;
	if (nbr < 0)
	{
		i++;
		nbr *= -1;
	}
	while (nbr > 9)
	{
		nbr /= 10;
		i++;
	}
	return (i);
}

char	*ft_itoa(int n)
{
	char			*result;
	int				i;
	long int		nbr;

	i = intlen(n);
	result = malloc(sizeof(char) * (i + 1));
	if (result == NULL)
		return (NULL);
	result[i] = '\0';
	nbr = n;
	if (nbr < 0)
	{
		result[0] = '-';
		nbr *= -1;
	}
	i--;
	while (nbr > 9)
	{
		result[i] = nbr % 10 + '0';
		i--;
		nbr /= 10;
	}
	result[i] = nbr + '0';
	return (result);
}
