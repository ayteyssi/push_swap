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
	int middle, t_bench *bench)
{
	int	to_find1;
	int	to_find2;

	to_find1 = middle - 1;
	to_find2 = middle + 1;
	while (*stack_b)
	{
		if ((*stack_b)->nb == to_find1 || (*stack_b)->nb == to_find1 - 1)
		{
			pa(stack_a, stack_b, bench->print, bench);
			if ((*stack_a)->nb == to_find1
				&& (*stack_a)->next->nb == to_find1 - 1)
				sa(stack_a, bench->print, bench);
			if ((*stack_a)->nb == to_find1 || (*stack_a)->next->nb == to_find1)
				to_find1 = (*stack_a)->nb - 1;
		}
		else if ((*stack_b)->nb == to_find2)
		{
			pa(stack_a, stack_b, bench->print, bench);
			ra(stack_a, bench->print, bench);
			to_find2++;
		}
		else
			rotate_b(stack_b, to_find1, to_find2, bench);
	}
}

void	simple_sort(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	int	middle;
	int	size_a;

	size_a = ft_lstsize(*stack_a);
	middle = size_a / 2;
	while (size_a - 1)
	{
		if ((*stack_a)->nb != middle)
		{
			pb(stack_a, stack_b, bench->print, bench);
			size_a--;
		}
		else
			ra(stack_a, bench->print, bench);
	}
	sorting(stack_a, stack_b, middle, bench);
}
