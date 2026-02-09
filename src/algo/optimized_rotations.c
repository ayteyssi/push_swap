/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   optimized_rotations.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/30 13:49:14 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/01/30 19:51:18 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	*determine_direction_b(t_stack *stack_b, int to_find)
{
	int		count_rb;
	int		lst_size;
	void	*to_return;

	count_rb = 0;
	lst_size = ft_lstsize(stack_b);
	while (count_rb < lst_size / 2)
	{
		if (stack_b->nb == to_find)
			break ;
		stack_b = stack_b->next;
		count_rb++;
	}
	if (stack_b->nb == to_find)
		to_return = &rb;
	else
		to_return = &rrb;
	return (to_return);
}

void	rotate_b(t_stack **stack_b, int to_find, t_bench *bench)
{
	static int	old_to_find = -1;
	static void	(*rotate_function)(t_stack **, int, t_bench *);

	if (old_to_find == to_find)
	{
		rotate_function(stack_b, bench->print, bench);
		return ;
	}
	old_to_find = to_find;
	rotate_function = determine_direction_b(*stack_b, to_find);
	rotate_function(stack_b, bench->print, bench);
}

void	*determine_direction_a(t_stack *stack_a, int min, int size_bucket)
{
	int		count_ra;
	int		lst_size;
	void	*to_return;

	count_ra = 0;
	lst_size = ft_lstsize(stack_a);
	while (count_ra < lst_size / 2)
	{
		if (stack_a->nb >= min && stack_a->nb <= min + size_bucket - 1)
			break ;
		stack_a = stack_a->next;
		count_ra++;
	}
	if (stack_a->nb >= min && stack_a->nb <= min + size_bucket - 1)
		to_return = &ra;
	else
		to_return = &rra;
	return (to_return);
}

void	rotate_a(t_stack **stack_a, int min, int size_bucket, t_bench *bench)
{
	static void	(*rotate_function)(t_stack **, int, t_bench *);

	rotate_function = determine_direction_a(*stack_a, min, size_bucket);
	rotate_function(stack_a, bench->print, bench);
}
