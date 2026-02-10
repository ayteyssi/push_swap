/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:07:30 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/02/05 15:44:55 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	ft_sqrt(int nb)
{
	int	c;

	if (nb < 0)
		return (-1);
	if (nb == 0)
		return (0);
	c = 0;
	while (c * c <= nb)
		c++;
	return (c - 1);
}

static int	find_min(t_stack *stack)
{
	int	min;

	min = stack->nb;
	while (stack)
	{
		if (stack->nb < min)
			min = stack->nb;
		stack = stack->next;
	}
	return (min);
}

static void	create_buckets(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	int	size_buckets;
	int	min;

	size_buckets = ft_sqrt(ft_lstsize(*stack_a)) * 2;
	min = find_min(*stack_a);
	while (*stack_a)
	{
		if ((*stack_a)->nb >= min && (*stack_a)->nb <= min + size_buckets - 1)
		{
			pb(stack_a, stack_b, bench->print, bench);
			if (*stack_a && (*stack_b)->nb == min)
				min = find_min(*stack_a);
		}
		rotate_a(stack_a, min, size_buckets, bench);
	}
}

void	medium_sort(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	int	to_find;

	to_find = ft_lstsize(*stack_a) - 1;
	create_buckets(stack_a, stack_b, bench);
	while (*stack_b)
	{
		if ((*stack_b)->nb == to_find || (*stack_b)->nb == to_find - 1)
		{
			pa(stack_a, stack_b, bench->print, bench);
			if ((*stack_a)->next && (*stack_a)->nb == to_find
				&& (*stack_a)->next->nb == to_find - 1)
				sa(stack_a, bench->print, bench);
			if ((*stack_a)->nb == to_find || ((*stack_a)->next
					&& (*stack_a)->next->nb == to_find))
				to_find = (*stack_a)->nb - 1;
		}
		else if (*stack_b)
			rotate_b(stack_b, to_find, -1, bench);
	}
}
