/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 18:37:15 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/01/30 19:08:13 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sorting(t_stack **stack_a, t_stack **stack_b,
	int max, t_bench *bench)
{
	int	to_find;

	to_find = max - 1;
	while (to_find > -1)
	{
		if ((*stack_b)->nb == to_find || (*stack_b)->nb == to_find - 1)
		{
			pa(stack_a, stack_b, bench->print, bench);
			if ((*stack_a)->nb == to_find
				&& (*stack_a)->next->nb == to_find - 1)
				sa(stack_a, bench->print, bench);
			if ((*stack_a)->nb == to_find || (*stack_a)->next->nb == to_find)
				to_find = (*stack_a)->nb - 1;
		}
		else
			rotate_b(stack_b, to_find, bench);
	}
}

void	simple_sort(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	int	max;
	int	size_a;

	size_a = ft_lstsize(*stack_a);
	max = size_a - 1;
	while (size_a - 1)
	{
		if ((*stack_a)->nb != max)
		{
			pb(stack_a, stack_b, bench->print, bench);
			size_a--;
		}
		else
			ra(stack_a, bench->print, bench);
	}
	sorting(stack_a, stack_b, max, bench);
}
