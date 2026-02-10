/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   select_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 09:42:49 by yghergho          #+#    #+#             */
/*   Updated: 2026/02/10 13:43:06 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	select_ad(double disorder, int lst_size)
{
	if (disorder < 0.2 || lst_size < 65)
		return (1);
	if (disorder < 0.5 || lst_size < 200)
		return (2);
	return (3);
}

int	is_sorted(t_stack **stack)
{
	t_stack	*current;

	current = *stack;
	while (current && current->next)
	{
		if (current->nb > current->next->nb)
			return (0);
		current = current->next;
	}
	return (1);
}

static double	compute_disorder(t_stack **stack)
{
	int		mistakes;
	int		total_pairs;
	t_stack	*current;
	t_stack	*next;

	mistakes = 0;
	total_pairs = 0;
	current = *stack;
	while (current)
	{
		next = current->next;
		while (next)
		{
			total_pairs++;
			if (current->nb > next->nb)
				mistakes++;
			next = next->next;
		}
		current = current->next;
	}
	if (total_pairs == 0)
		return (0.0);
	return ((double)mistakes / (double)total_pairs);
}

static	void	init_bench(t_bench *bench)
{
	bench->sa = 0;
	bench->sb = 0;
	bench->ss = 0;
	bench->pa = 0;
	bench->pb = 0;
	bench->ra = 0;
	bench->rb = 0;
	bench->rr = 0;
	bench->rra = 0;
	bench->rrb = 0;
	bench->rrr = 0;
	bench->print = 1;
}

void	select_sort(t_stack **stack_a, t_config *config)
{
	t_stack	*stack_b;
	t_bench	bench;
	double	disorder;
	int		lst_size;
	int		adaptive;

	stack_b = NULL;
	lst_size = ft_lstsize(*stack_a);
	disorder = compute_disorder(stack_a);
	adaptive = select_ad(disorder, lst_size);
	init_bench(&bench);
	if (config->mode == 's' || (config->mode == 'a' && adaptive == 1))
		simple_sort(stack_a, &stack_b, &bench);
	if (config->mode == 'm' || (config->mode == 'a' && adaptive == 2))
		medium_sort(stack_a, &stack_b, &bench);
	if (config->mode == 'c' || (config->mode == 'a' && adaptive == 3))
		complex_sort(stack_a, &stack_b, &bench);
	if (config->is_bench)
		display_bench(&bench, disorder, lst_size, config->mode);
}
