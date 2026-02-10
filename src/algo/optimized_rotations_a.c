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

static int	count_ra(t_stack *stack_a, int min, int lst_size, int size_bucket)
{
	int	nb_ra;

	nb_ra = 0;
	while (nb_ra < lst_size / 2)
	{
		if (stack_a->nb >= min && stack_a->nb <= min + size_bucket - 1)
			break ;
		stack_a = stack_a->next;
		nb_ra++;
	}
	return (nb_ra);
}

static int	count_rra(t_stack *stack_a, int min, int lst_size, int size_bucket)
{
	int	nb_move;
	int	nb_rra;
	int	count_element;

	count_element = 0;
	nb_move = lst_size / 2;
	while (count_element < lst_size / 2)
	{
		stack_a = stack_a->next;
		count_element++;
	}
	nb_rra = nb_move;
	while (stack_a)
	{
		if (stack_a->nb >= min && stack_a->nb <= min + size_bucket - 1)
			nb_rra = nb_move;
		stack_a = stack_a->next;
		nb_move--;
	}
	return (nb_rra);
}

static void	*determine_direction_a(t_stack *stack_a, int min, int size_bucket)
{
	int		nb_ra;
	int		nb_rra;
	int		lst_size;

	lst_size = ft_lstsize(stack_a);
	nb_rra = lst_size / 2;
	nb_ra = count_ra(stack_a, min, lst_size, size_bucket);
	nb_rra = count_rra(stack_a, min, lst_size, size_bucket);
	if (nb_ra < nb_rra)
		return (&ra);
	return (&rra);
}

void	rotate_a(t_stack **stack_a, int min, int size_bucket, t_bench *bench)
{
	static int	old_min = -1;
	static void	(*rotate_function)(t_stack **, int, t_bench *);

	if (old_min == min)
	{
		rotate_function(stack_a, bench->print, bench);
		return ;
	}
	old_min = min;
	rotate_function = determine_direction_a(*stack_a, min, size_bucket);
	rotate_function(stack_a, bench->print, bench);
}
