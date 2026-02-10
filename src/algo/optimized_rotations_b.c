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

static int	count_rb(t_stack *stack_b, int to_find1, int to_find2, int lst_size)
{
	int	nb_rb;

	nb_rb = 0;
	while (nb_rb < lst_size / 2)
	{
		if (stack_b->nb == to_find1 || stack_b->nb == to_find2)
			break ;
		stack_b = stack_b->next;
		nb_rb++;
	}
	return (nb_rb);
}

static int	count_rrb(t_stack *stack_b, int to_find1,
		int to_find2, int lst_size)
{
	int	nb_rrb;
	int	nb_move;
	int	count_element;

	count_element = 0;
	while (count_element < lst_size / 2)
	{
		stack_b = stack_b->next;
		count_element++;
	}
	nb_rrb = lst_size / 2;
	nb_move = lst_size / 2;
	while (stack_b)
	{
		if (stack_b->nb == to_find1 || stack_b->nb == to_find2)
			nb_rrb = nb_move;
		stack_b = stack_b->next;
		nb_move--;
	}
	return (nb_rrb);
}

static void	*determine_direction_b(t_stack *stack_b, int to_find1, int to_find2)
{
	int		nb_rb;
	int		nb_rrb;
	int		lst_size;

	lst_size = ft_lstsize(stack_b);
	nb_rrb = lst_size / 2;
	nb_rb = count_rb(stack_b, to_find1, to_find2, lst_size);
	if (to_find2 != -1)
		nb_rrb = count_rrb(stack_b, to_find1, to_find2, lst_size);
	if (nb_rb < nb_rrb)
		return (&rb);
	return (&rrb);
}

void	rotate_b(t_stack **stack_b, int to_find1, int to_find2, t_bench *bench)
{
	static int	old_to_find1 = -1;
	static int	old_to_find2 = -1;
	static void	(*rotate_function)(t_stack **, int, t_bench *);

	if (old_to_find1 == to_find1 && old_to_find2 == to_find2)
	{
		rotate_function(stack_b, bench->print, bench);
		return ;
	}
	old_to_find1 = to_find1;
	old_to_find2 = to_find2;
	rotate_function = determine_direction_b(*stack_b, to_find1, to_find2);
	rotate_function(stack_b, bench->print, bench);
}
