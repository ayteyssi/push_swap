/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/22 07:47:50 by yghergho          #+#    #+#             */
/*   Updated: 2026/01/27 11:58:28 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	has_syntax_error(char *str)
{
	int	i;

	i = 0;
	if (!str || !str[0])
		return (1);
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (!str[i])
		return (1);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (1);
		if (i > 11)
			return (1);
		i++;
	}
	return (0);
}

static int	insert_to_temp(t_tab *temp, int size, int nb)
{
	int	i;
	int	higher;

	i = 0;
	higher = 0;
	while (i < size)
	{
		if (temp[i].nb == nb)
			return (1);
		if (temp[i].nb > nb)
			temp[i].index++;
		else
			higher++;
		i++;
	}
	temp[i].nb = nb;
	temp[i].index = higher;
	return (0);
}

static int	parse_to_temp(t_tab *temp, int size, char *str)
{
	long int	nb;

	if (has_syntax_error(str))
		return (1);
	nb = ft_atol(str);
	if (nb > INT_MAX || nb < INT_MIN)
		return (1);
	if (insert_to_temp(temp, size, (int)nb))
		return (1);
	return (0);
}

static int	temp_to_stack(t_stack **stack, t_tab *temp, int size)
{
	int		i;
	t_stack	*new;

	i = 0;
	while (i < size)
	{
		new = malloc(sizeof(t_stack));
		if (!new)
			return (1);
		new->nb = temp[i].index;
		new->next = NULL;
		ft_lstadd_back(stack, new);
		i++;
	}
	return (0);
}

int	process_args(int size, char **av, t_stack **stack)
{
	int		i;
	t_tab	*temp;

	temp = malloc(sizeof(t_tab) * size);
	if (!temp)
		return (1);
	i = 0;
	while (av[i])
	{
		if (parse_to_temp(temp, i, av[i]))
		{
			free(temp);
			return (1);
		}
		i++;
	}
	if (temp_to_stack(stack, temp, size))
	{
		free(temp);
		return (1);
	}
	free(temp);
	return (0);
}
