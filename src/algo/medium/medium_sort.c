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

static void	create_bucket(t_stack **stack_a, t_stack **stack_b,
	int size_bucket, t_bench *bench)
{
	int	min;
	int	found_nbs;

	found_nbs = 0;
	min = find_min(*stack_a);
	while (found_nbs < size_bucket)
	{
		if ((*stack_a)->nb >= min && (*stack_a)->nb <= min + size_bucket - 1)
		{
			found_nbs++;
			pb(stack_a, stack_b, bench->print, bench);
		}
		rotate_a(stack_a, min, size_bucket, bench);
	}
}

static void	create_buckets(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	int	size_buckets;

	size_buckets = ft_sqrt(ft_lstsize(*stack_a)) * 2;
	while (ft_lstsize(*stack_a) > size_buckets)
	{
		create_bucket(stack_a, stack_b, size_buckets, bench);
	}
	while ((*stack_a))
		pb(stack_a, stack_b, bench->print, bench);
}

void	medium_sort(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	int	to_find;

	to_find = ft_lstsize(*stack_a) - 1;
	create_buckets(stack_a, stack_b, bench);
	while (*stack_b)
	{
		if ((*stack_b)->nb == to_find)
		{
			pa(stack_a, stack_b, bench->print, bench);
			to_find--;
		}
		if (*stack_b && (*stack_b)->nb != to_find)
			rotate_b(stack_b, to_find, bench);
	}
}
