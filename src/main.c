/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 13:57:36 by yghergho          #+#    #+#             */
/*   Updated: 2026/01/30 20:14:03 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

#include "push_swap.h"

static int	ft_error(t_stack **stack)
{
	if (stack && *stack)
	{
		free_stack(stack);
	}
	write(2, "Error\n", 7);
	return (1);
}

static	void	init_config(t_config *config)
{
	config->is_mode = 0;
	config->is_bench = 0;
	config->mode = 'a';
}

int	main(int ac, char **av)
{
	t_stack		*stack_a;
	t_config	config;
	int			i;

	stack_a = NULL;
	init_config(&config);
	if (ac < 2)
		return (0);
	i = 1;
	while (av[i] && ft_strncmp(av[i], "--", 2) == 0)
	{
		if (parse_flags(av[i], &config))
			return (ft_error(&stack_a));
		i++;
	}
	if (process_args(ac - i, &av[i], &stack_a))
		return (ft_error(&stack_a));
	if (!is_sorted(&stack_a))
		select_sort(&stack_a, &config);
	free_stack(&stack_a);
	return (0);
}
