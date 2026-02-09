/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 15:21:41 by ayteyssi          #+#    #+#             */
/*   Updated: 2025/11/20 14:54:17 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_back(t_stack **lst, t_stack *new)
{
	t_stack	*element;

	if (*lst == NULL)
	{
		new->next = NULL;
		*lst = new;
		return ;
	}
	element = *lst;
	while (element->next)
	{
		element = element->next;
	}
	element->next = new;
}
