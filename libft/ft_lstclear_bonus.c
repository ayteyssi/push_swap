/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 12:34:16 by ayteyssi          #+#    #+#             */
/*   Updated: 2025/11/20 15:03:08 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstclear(t_list **lst, void (*del)(void*))
{
	t_list	*element;
	t_list	*next_element;

	element = *lst;
	while (element)
	{
		next_element = element->next;
		ft_lstdelone(element, del);
		element = next_element;
	}
	*lst = NULL;
}
