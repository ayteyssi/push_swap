/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/22 14:46:22 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/02/05 12:04:23 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_sorted_b(t_stack **stack_b)
{
	t_stack	*current;

	current = *stack_b;
	while (current && current->next)
	{
		if (current->nb < current->next->nb)
			return (0);
		current = current->next;
	}
	return (1);
}

static void	optimized_push_back(t_stack **stack_a, t_stack **stack_b,
		int x, t_bench *bench)
{
	int	stack_element;
	int	stack_size;

	stack_element = 0;
	stack_size = ft_lstsize(*stack_b);
	if (!is_sorted_b(stack_b))
	{
		while (stack_element < stack_size)
		{
			if ((((*stack_b)->nb >> (x + 1)) & 1) == 0)
				rb(stack_b, bench->print, bench);
			else
				pa(stack_a, stack_b, bench->print, bench);
			stack_element++;
		}
	}
}

static void	sort_on_x_bit(t_stack **stack_a, t_stack **stack_b,
		int x, t_bench *bench)
{
	int	stack_element;
	int	stack_size;

	stack_element = 0;
	stack_size = ft_lstsize(*stack_a);
	while (stack_element < stack_size)
	{
		if ((((*stack_a)->nb >> x) & 1) == 1)
			ra(stack_a, bench->print, bench);
		else
			pb(stack_a, stack_b, bench->print, bench);
		stack_element++;
	}
	optimized_push_back(stack_a, stack_b, x, bench);
}

static int	binary_size(int nb)
{
	int	nb_div;

	nb_div = 0;
	if (nb == 0)
		return (1);
	while (nb)
	{
		nb /= 2;
		nb_div++;
	}
	return (nb_div);
}

void	complex_sort(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	int	rep_max;
	int	nb_rep;

	rep_max = binary_size(ft_lstsize(*stack_a) - 1);
	nb_rep = 0;
	while (nb_rep < rep_max)
	{
		sort_on_x_bit(stack_a, stack_b, nb_rep, bench);
		nb_rep++;
	}
	while (*stack_b)
		pa(stack_a, stack_b, bench->print, bench);
}
